// SPDX-License-Identifier: MIT
// Test-only helper. Loaded exclusively by test.sh into its isolated KWin.
#include <effect/effecthandler.h>
#include <effect/effectwindow.h>
#include <window.h>
#include <scene/windowitem.h>
#include <QQmlExtensionPlugin>
#include <QDBusConnection>
#include <QRasterWindow>
#include <QPainter>
#include <qqml.h>
#include <memory>

class InternalTestWindow : public QRasterWindow {
public:
    InternalTestWindow() { setTitle("WinMascot internal switcher regression"); resize(540,180); }
protected:
    void paintEvent(QPaintEvent *) override { QPainter p(this);p.fillRect(QRect(QPoint(),size()),Qt::darkGray); }
};

class SwitcherProbe : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.WinMascotSwitcherProbe")
public:
    SwitcherProbe(QObject *parent=nullptr):QObject(parent) {
        QDBusConnection::sessionBus().registerObject("/WinMascotSwitcherProbe",this,QDBusConnection::ExportScriptableSlots);
    }
    ~SwitcherProbe() override { closeSwitcher();QDBusConnection::sessionBus().unregisterObject("/WinMascotSwitcherProbe"); }
public Q_SLOTS:
    Q_SCRIPTABLE void showInternalWindow() { m_window=std::make_unique<InternalTestWindow>();m_window->show(); }
    Q_SCRIPTABLE void hideInternalWindow() { m_window.reset(); }
    Q_SCRIPTABLE void openSwitcher() { KWin::effects->tabBoxAdded(0); }
    Q_SCRIPTABLE void closeSwitcher() { KWin::effects->tabBoxClosed(); }
    Q_SCRIPTABLE QString state(const QString &caption) {
        for (auto w:KWin::effects->stackingOrder()) if(w->caption()==caption)
            return QString("opacity=%1; identity=%2; internal=%3").arg(w->window()->opacity()).arg(w->windowItem()->transform().isIdentity()).arg(w->internalWindow()!=nullptr);
        return "missing";
    }
private:
    std::unique_ptr<InternalTestWindow> m_window;
};

class SwitcherProbePlugin:public QQmlExtensionPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)
public:
    void registerTypes(const char *uri) override { qmlRegisterType<SwitcherProbe>(uri,1,0,"SwitcherProbe"); }
};
#include "switcher_probe.moc"
