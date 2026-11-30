// SPDX-License-Identifier: MIT
#include <effect/effect.h>
#include <effect/effecthandler.h>
#include <effect/effectwindow.h>
#include <scene/imageitem.h>
#include <scene/itemgeometry.h>
#include <QtConcurrentRun>
#include <QFutureWatcher>
#include <scene/windowitem.h>
#include <scene/workspacescene.h>
#include <window.h>

#include <QQmlExtensionPlugin>
#include <qqml.h>
#include <QDBusConnection>
#include <QElapsedTimer>
#include <QPainter>
#include <QPointer>
#include <QTimer>
#include <QUrl>
#include <QDir>
#include <algorithm>
#include <cmath>
#include <memory>

namespace {
double unit(double v) { return std::clamp(v, 0.0, 1.0); }
double smooth(double v) { v = unit(v); return v*v*(3-2*v); }
double outCubic(double v) { return 1-std::pow(1-unit(v), 3); }
QPointF mix(QPointF a, QPointF b, double t) { return a+(b-a)*t; }
}

// One immutable atlas/texture; frame changes only update texture coordinates.
class SpriteAtlasItem : public KWin::ImageItem
{
public:
    explicit SpriteAtlasItem(KWin::Item *parent) : ImageItem(parent) {}
    void setFrame(int frame)
    {
        if (m_frame == frame) return;
        m_frame = frame;
        discardQuads();
        scheduleRepaint(rect());
    }
protected:
    KWin::WindowQuadList buildQuads(KWin::ItemRenderer *renderer) const override
    {
        auto quads = ImageItem::buildQuads(renderer);
        // Preserve the renderer's coordinate convention (normalized or pixels).
        for (auto &quad : quads) {
            const double minU = quad[0].u(), maxU = quad[2].u();
            const double minV = quad[0].v(), maxV = quad[2].v();
            const double x = (m_frame % 8) * 642 + 1;
            const double y = (m_frame / 8) * 642 + 1;
            for (int n = 0; n < 4; ++n) {
                const auto old = quad[n];
                const double u = (old.u()-minU)/(maxU-minU);
                const double v = (old.v()-minV)/(maxV-minV);
                quad[n] = KWin::WindowVertex(old.x(), old.y(),
                    minU + (maxU-minU)*(x+u*640)/m_image.width(),
                    minV + (maxV-minV)*(y+v*640)/m_image.height());
            }
        }
        return quads;
    }
private:
    int m_frame = 0;
};

class MascotController : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.WinMascot")
    Q_PROPERTY(QObject* ownerEffect MEMBER m_owner)
    Q_PROPERTY(QUrl assetDirectory MEMBER m_assets)
    Q_PROPERTY(QString spriteDirectory MEMBER m_spriteDirectory)
    Q_PROPERTY(int durationMs MEMBER m_duration)
    Q_PROPERTY(int characterHeight MEMBER m_characterHeight)
    Q_PROPERTY(bool centerWindows MEMBER m_centerWindows)
public:
    explicit MascotController(QObject *parent = nullptr) : QObject(parent)
    {
        using namespace KWin;
        m_clock.start();
        // Follow actual compositor frames instead of a free-running 62.5 Hz timer.
        connect(effects->scene(), &WorkspaceScene::preFrameRender, this, [this]() {
            if (m_active) advance();
        });
        connect(effects->scene(), &WorkspaceScene::frameRendered, this, [this]() {
            if (m_active) repaintAnimation();
        });
        connect(&m_loader, &QFutureWatcher<QImage>::finished, this, [this]() {
            const QImage atlas = m_loader.result();
            if (atlas.isNull()) { qWarning("Win Mascot: could not load sprite atlas"); return; }
            m_character = std::make_unique<SpriteAtlasItem>(effects->scene()->overlayItem());
            m_character->setImage(atlas);
            m_character->setZ(1000);
            m_character->setVisible(false);
            m_spriteCount = 47;
        });
        // QML assigns assetDirectory before this queued startup callback runs.
        QTimer::singleShot(0, this, &MascotController::loadFramesAsync);
        connect(effects, &EffectsHandler::windowAdded, this, &MascotController::windowAdded);
        connect(effects, &EffectsHandler::windowClosed, this, [this](EffectWindow *w) {
            if (w == m_window) finish();
        });
        connect(effects, &EffectsHandler::tabBoxAdded, this, [this](int) {
            m_switcherActive = true;
            finish();
        });
        connect(effects, &EffectsHandler::tabBoxClosed, this, [this]() {
            m_switcherActive = false;
        });
        // Cursor notifications are already enabled for button changes. Keep the
        // last click, rather than sampling a cursor that may move while loading.
        connect(effects, &EffectsHandler::mouseChanged, this,
            [this](QPointF pos, QPointF, Qt::MouseButtons buttons, Qt::MouseButtons old,
                   Qt::KeyboardModifiers, Qt::KeyboardModifiers) {
                if (buttons.testFlag(Qt::LeftButton) && !old.testFlag(Qt::LeftButton)) {
                    m_lastClick = pos;
                    m_clickTime = m_clock.elapsed();
                }
            });
        m_registered = QDBusConnection::sessionBus().registerObject(
            QStringLiteral("/WinMascot"), this, QDBusConnection::ExportScriptableSlots);
    }

    ~MascotController() override
    {
        finish();
        m_loader.waitForFinished();
        m_character.reset();
        if (m_registered) QDBusConnection::sessionBus().unregisterObject(QStringLiteral("/WinMascot"));
    }

public Q_SLOTS:
    Q_SCRIPTABLE void preview()
    {
        using namespace KWin;
        if (m_switcherActive || effects->isScreenLocked() || effects->activeFullScreenEffect()) return;
        const auto area = effects->clientArea(WorkArea, effects->cursorPos().toPoint());
        const QPointF origin(area.center().x()-area.width()*.23, area.bottom()-32);
        begin(nullptr, origin, QRectF(area.center().x()-320, area.center().y()-210, 640, 420));
    }
    Q_SCRIPTABLE void cancel() { finish(); }
    Q_SCRIPTABLE QString status() const
    {
        return QStringLiteral("active=%1; started=%2; completed=%3; sprites=%4; duration=%6; last=%5; switcher=%7; clock=render; updates=%8; meanIntervalMs=%9; maxIntervalMs=%10")
            .arg(m_active).arg(m_started).arg(m_completed).arg(m_spriteCount).arg(m_lastCaption).arg(m_duration).arg(m_switcherActive)
            .arg(m_updates).arg(m_updates > 1 ? m_intervalSum/(m_updates-1) : 0, 0, 'f', 2).arg(m_maxInterval, 0, 'f', 2);
    }

private:
    void windowAdded(KWin::EffectWindow *w)
    {
        using namespace KWin;
        // Alt+Tab creates an internal KWin window. It can have Normal type,
        // so normalWindow alone does not identify a newly launched app.
        if (m_switcherActive || w->internalWindow() || !m_character) return;
        if (!w->isNormalWindow() || w->isDialog() || !w->isManaged() || !w->isVisible()
            || !w->isOnCurrentDesktop() || !w->isOnCurrentActivity() || w->isFullScreen()
            || effects->isScreenLocked() || effects->activeFullScreenEffect()
            || effects->animationTimeFactor() <= 0) return;
        const auto cls = w->windowClass().toLower();
        if (cls.contains("plasmashell") || cls.contains("ksmserver")
            || cls.contains("ksplash") || cls.contains("lockscreen")) return;
        auto area = effects->clientArea(WorkArea, w);
        auto geom = w->frameGeometry();
        if (geom.width() < 120 || geom.height() < 90) return;
        const auto icon = w->iconGeometry();
        QPointF origin;
        if (!icon.isEmpty() && icon.width() < 400 && icon.height() < 400) {
            origin = icon.center();
        } else if (m_clock.elapsed()-m_clickTime < 10000) {
            origin = m_lastClick;
        } else {
            origin = effects->cursorPos();
        }
        // Respect maximization, tiling, fullscreen, and placement rules.
        if (m_centerWindows && w->isMovable() && w->window()->maximizeMode() == MaximizeRestore
            && !w->window()->tile() && !w->window()->quickTileMode()) {
            auto centered = geom;
            centered.moveCenter(area.center());
            w->window()->move(centered.topLeft());
            geom = w->frameGeometry();
        }
        m_lastCaption = w->caption();
        begin(w, origin, QRectF(geom));
    }

    void loadFramesAsync()
    {
        // Priority: per-effect setting, environment override, bundled default pack.
        QString directory = m_spriteDirectory.trimmed();
        if (directory.isEmpty()) directory = qEnvironmentVariable("WIN_MASCOT_SPRITE_DIR");
        if (directory.isEmpty()) directory = m_assets.toLocalFile();
        if (directory.startsWith(QStringLiteral("~/"))) directory = QDir::home().filePath(directory.mid(2));
        const QUrl localUrl(directory);
        if (localUrl.isLocalFile()) directory = localUrl.toLocalFile();
        if (!QDir::isAbsolutePath(directory)) {
            qWarning("Win Mascot: sprite directory must be an absolute local path");
            return;
        }
        m_loader.setFuture(QtConcurrent::run([directory]() {
            QImage atlas(8*642, 6*642, QImage::Format_ARGB32_Premultiplied);
            if (atlas.isNull()) return QImage();
            atlas.fill(Qt::transparent);
            QPainter painter(&atlas);
            for (int n=0; n<47; ++n) {
                const QImage frame(directory+QStringLiteral("/frame_%1.png").arg(n,3,10,QChar('0')));
                if (frame.isNull() || frame.size()!=QSize(640,640)) return QImage();
                painter.drawImage(QPoint((n%8)*642+1,(n/8)*642+1),frame);
            }
            painter.end();
            return atlas;
        }));
    }

    QRectF animationBounds() const
    {
        QRectF result;
        const KWin::Item *items[] = {m_character.get(),m_icon.get(),m_preview.get(),m_container.data()};
        for (const auto *item : items) {
            if (item && item->isVisible()) {
                const QRectF bounds = static_cast<QRectF>(item->mapToScene(item->boundingRect()));
                result = result.isEmpty() ? bounds : result.united(bounds);
            }
        }
        return result;
    }

    void repaintAnimation()
    {
        const QRectF current = animationBounds();
        const QRectF damage = m_lastDamage.isEmpty() ? current : current.united(m_lastDamage);
        m_lastDamage = current;
        if (!damage.isEmpty()) KWin::effects->addRepaint(KWin::RectF(damage.adjusted(-8,-8,8,8)));
    }

    void begin(KWin::EffectWindow *w, QPointF origin, QRectF target)
    {
        using namespace KWin;
        finish();
        if (!m_character) return;
        m_window = w;
        m_origin = origin;
        m_target = target;
        auto area = w ? effects->clientArea(WorkArea, w) : effects->clientArea(WorkArea, origin.toPoint());
        m_area = QRectF(area);
        m_height = std::clamp(double(m_characterHeight), 160.0, std::min(600.0, m_area.height()*.65));
        m_width = m_height;
        m_mirror = m_target.center().x() > origin.x();
        // Place the character beside the clicked launcher, above the panel.
        m_base = QPointF(std::clamp(origin.x()+(m_mirror ? -m_width*.75 : -m_width*.25),
                                  m_area.left()+8, m_area.right()-m_width-8),
                         std::clamp(origin.y()-m_height*.45, m_area.top()+8, m_area.bottom()-m_height-8));
        auto overlay = effects->scene()->overlayItem();
        // Keep the atlas item and GPU texture alive between animations.
        m_character->setVisible(true);
        m_character->setSize(QSizeF(m_width,m_height));
        m_icon = std::make_unique<ImageItem>(overlay);
        m_icon->setZ(1001);
        QIcon icon = w ? w->icon() : QIcon::fromTheme(QStringLiteral("system-file-manager"));
        if (icon.isNull()) icon = QIcon::fromTheme(QStringLiteral("application-x-executable"));
        m_icon->setImage(icon.pixmap(192,192).toImage());
        if (w) {
            w->setData(WindowAddedGrabRole, QVariant::fromValue(static_cast<void*>(m_owner)));
            m_container = w->windowItem();
            m_savedTransform = m_container->transform();
            m_savedOpacity = w->window()->opacity();
            m_itemEffect = std::make_unique<ItemEffect>(m_container);
            w->elevate(true);
            m_moveConnection = connect(w, &EffectWindow::windowStartUserMovedResized, this, [this](EffectWindow *) { finish(); });
        } else {
            // Only the shortcut preview uses a painted stand-in. Real launches
            // always animate the live compositor window, including decorations.
            QImage im(640,420,QImage::Format_ARGB32_Premultiplied);im.fill(Qt::transparent);
            QPainter p(&im);p.setRenderHint(QPainter::Antialiasing);
            p.setPen(QColor("#5b6274"));p.setBrush(QColor("#202532"));p.drawRoundedRect(QRectF(1,1,638,418),16,16);
            p.setPen(QColor("#ece4da"));p.setFont(QFont("sans-serif",13));p.drawText(QRect(22,8,560,32),Qt::AlignVCenter,"Win Mascot");
            p.setPen(QColor("#ab9fa5"));p.drawText(QRect(0,80,640,260),Qt::AlignCenter,"Mascot → icon → window");p.end();
            m_preview = std::make_unique<ImageItem>(overlay);m_preview->setZ(999);m_preview->setImage(im);
        }
        m_started++;
        m_updates = 0;
        m_intervalSum = m_maxInterval = m_lastUpdate = 0;
        m_lastDamage = {};
        m_active = true;
        m_elapsed.restart();
        advance();
        repaintAnimation();
    }

    QPointF hand(double x, double y) const
    {
        return m_base + QPointF((m_mirror ? 1-x : x)*m_width,y*m_height);
    }

    void advance()
    {
        using namespace KWin;
        if (effects->isScreenLocked() || effects->activeFullScreenEffect()) { finish();return; }
        const double nowMs = double(m_elapsed.nsecsElapsed())/1e6;
        if (m_updates > 0) {
            const double interval = nowMs-m_lastUpdate;
            m_intervalSum += interval;
            m_maxInterval = std::max(m_maxInterval,interval);
        }
        m_lastUpdate = nowMs;
        ++m_updates;
        const double t = unit(nowMs/std::clamp(m_duration,600,4000));
        if (t >= 1) { m_completed++;finish();return; }
        int frame;
        if (t < .24) frame = std::min(10,int(t/.24*11));
        else if (t < .44) frame = 11+std::min(11,int((t-.24)/.20*12));
        else if (t < .64) frame = 23+std::min(11,int((t-.44)/.20*12));
        else frame = 35+std::min(11,int((t-.64)/.25*12));
        if (frame != m_frame) { m_character->setFrame(frame);m_frame = frame; }
        const double reveal = outCubic(t/.12);
        const double vanish = 1-smooth((t-.78)/.15);
        m_character->setOpacity(reveal*vanish);
        m_character->setPosition(m_base+QPointF(0,(1-reveal)*28+(1-vanish)*12));
        QTransform mirror;
        if (m_mirror) { mirror.translate(m_width,0);mirror.scale(-1,1); }
        m_character->setTransform(mirror);

        const auto catchHand = hand(.09,.54);
        const auto windHand = hand(.26,.23);
        const auto throwHand = hand(.25,.27);
        QPointF position;
        double iconSize = 48;
        if (t < .24) position = mix(m_origin,catchHand,smooth((t-.08)/.16));
        else if (t < .44) position = mix(catchHand,windHand,smooth((t-.24)/.20));
        else if (t < .50) position = mix(windHand,throwHand,smooth((t-.44)/.06));
        else {
            const double u = outCubic((t-.50)/.32);
            const auto dest = m_target.center();
            const auto ctrl = QPointF((throwHand.x()+dest.x())/2,std::min(throwHand.y(),dest.y())-m_area.height()*.14);
            position = throwHand*(1-u)*(1-u)+ctrl*(2*u*(1-u))+dest*u*u;
            iconSize = 48+100*smooth((t-.50)/.32);
        }
        m_icon->setSize(QSizeF(iconSize,iconSize));
        m_icon->setPosition(position-QPointF(iconSize/2,iconSize/2));
        m_icon->setOpacity((1-smooth((t-.73)/.12))*smooth(t/.08));
        const double rotation = t>.5 ? (m_mirror?1:-1)*std::sin(unit((t-.5)/.32)*M_PI)*30 : 0;
        m_icon->setTransform(QTransform().translate(iconSize/2,iconSize/2).rotate(rotation).translate(-iconSize/2,-iconSize/2));

        const double unfold = outCubic((t-.70)/.30);
        const double windowOpacity = smooth((t-.70)/.12);
        // Start with the square icon's geometry and unfold into the real frame.
        if (m_window) m_target = QRectF(m_window->frameGeometry());
        const QSizeF size = QSizeF(iconSize,iconSize)*(1-unfold)+m_target.size()*unfold;
        const auto center = mix(position,m_target.center(),unfold);
        const QRectF rect(center-QPointF(size.width()/2,size.height()/2),size);
        if (m_container && m_window) {
            const auto geom = m_window->frameGeometry();
            QTransform tr;
            tr.translate(rect.x()-geom.x(),rect.y()-geom.y());
            tr.scale(rect.width()/geom.width(),rect.height()/geom.height());
            m_container->setTransform(tr*m_savedTransform);
            m_window->window()->setOpacity(m_savedOpacity*windowOpacity*0.999);
        }
        if (m_preview) { m_preview->setGeometry(RectF(rect));m_preview->setOpacity(windowOpacity); }
    }

    void finish()
    {
        using namespace KWin;
        if (!m_active && !m_window && !m_icon && !m_preview) return;
        const QRectF previous = animationBounds().united(m_lastDamage);
        m_active = false;
        disconnect(m_moveConnection);
        if (m_container) m_container->setTransform(m_savedTransform);
        if (m_window) m_window->window()->setOpacity(m_savedOpacity);
        m_itemEffect.reset();
        const QRectF restored = animationBounds();
        m_container = nullptr;
        if (m_window) {
            if (m_window->data(WindowAddedGrabRole).value<void*>() == m_owner)
                m_window->setData(WindowAddedGrabRole,QVariant());
            m_window->elevate(false);
        }
        m_window = nullptr;
        if (m_character) m_character->setVisible(false);
        m_icon.reset();m_preview.reset();m_frame=-1;
        m_lastDamage = {};
        if (effects) effects->addRepaint(RectF(previous.united(restored).adjusted(-8,-8,8,8)));
    }

    QObject *m_owner = nullptr;
    QUrl m_assets;
    QString m_spriteDirectory;
    int m_duration=1500,m_characterHeight=300;
    bool m_centerWindows=true,m_mirror=false,m_registered=false,m_switcherActive=false;
    bool m_active = false;
    QFutureWatcher<QImage> m_loader;
    int m_spriteCount=0,m_updates=0;
    double m_lastUpdate=0,m_intervalSum=0,m_maxInterval=0;
    QRectF m_lastDamage;
    QMetaObject::Connection m_moveConnection;
    QElapsedTimer m_elapsed,m_clock;
    qint64 m_clickTime=-20000;
    QPointF m_lastClick,m_origin,m_base;
    QRectF m_target,m_area;
    double m_width=240,m_height=300,m_savedOpacity=1;
    int m_frame=-1,m_started=0,m_completed=0;
    QString m_lastCaption;
    QTransform m_savedTransform;
    QPointer<KWin::EffectWindow> m_window;
    QPointer<KWin::Item> m_container;
    std::unique_ptr<KWin::ItemEffect> m_itemEffect;
    std::unique_ptr<SpriteAtlasItem> m_character;
    std::unique_ptr<KWin::ImageItem> m_icon,m_preview;
};

class WinMascotPlugin : public QQmlExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)
public:
    void registerTypes(const char *uri) override { qmlRegisterType<MascotController>(uri,1,0,"MascotController"); }
};

#include "winmascot.moc"
