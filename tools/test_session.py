#!/usr/bin/env python
# SPDX-License-Identifier: MIT
"""Run ONLY inside the isolated nested KWin session started by tools/test-kwin.sh."""
import json
import os
from pathlib import Path
import subprocess
import sys
from PySide6.QtCore import QTimer, Qt
from PySide6.QtGui import QColor, QIcon, QPainter, QLinearGradient, QFont
from PySide6.QtWidgets import QApplication, QWidget, QLabel, QVBoxLayout, QPushButton

ROOT = Path(__file__).resolve().parents[1]
BUILD = Path(os.environ.get('WIN_MASCOT_BUILD_DIR', ROOT/'build')).resolve()
EFFECT_ID = (BUILD/'effect-id.txt').read_text().strip()
app = QApplication(sys.argv)
QIcon.setThemeName("breeze")
windows = []
results = []

def bus(path, method, *args):
    p = subprocess.run(["qdbus6", "org.kde.KWin", path, method, *args], capture_output=True, text=True, timeout=8)
    text = p.stdout.strip() or p.stderr.strip()
    print(path, method, p.returncode, text, flush=True)
    results.append({"method": method, "returncode": p.returncode, "result": text})
    return text

class Backdrop(QWidget):
    def paintEvent(self, event):
        p = QPainter(self)
        gradient = QLinearGradient(0, 0, self.width(), self.height())
        gradient.setColorAt(0, QColor("#151a2e")); gradient.setColorAt(1, QColor("#392d48"))
        p.fillRect(self.rect(), gradient)
        p.setPen(QColor("#bdb3c7")); p.setFont(QFont("sans-serif", 14))
        p.drawText(36, 48, "WinMascot · Window launch")
        p.setPen(QColor("#776c89"));p.setFont(QFont("sans-serif", 10))
        p.drawText(36, 74, "Isolated KWin test desktop")
        for i,name in enumerate(["system-file-manager", "utilities-terminal", "internet-web-browser"]):
            icon = QIcon.fromTheme(name)
            icon.paint(p, 374+i*120, 620, 48, 48)
        p.end()

backdrop = Backdrop()
backdrop.setWindowFlags(Qt.FramelessWindowHint)
backdrop.setGeometry(0,0,1280,720)
backdrop.setWindowTitle("WinMascot Test Desktop")
backdrop.show()

def capture(name):
    # Spectacle talks only to this nested session bus/compositor.
    path = BUILD / f"{name}.png"
    p = subprocess.Popen(["spectacle", "-b", "-n", "-f", "-o", str(path)], stdout=subprocess.DEVNULL, stderr=(BUILD/"spectacle.log").open("a"))
    QTimer.singleShot(3500, lambda: p.terminate() if p.poll() is None else None)

def make_window(title):
    w = QWidget();w.setWindowTitle(title);w.setWindowIcon(QIcon.fromTheme("system-file-manager"))
    w.setStyleSheet("QWidget { background: #202532; color: #ede4da; } QLabel { font-size: 22px; }")
    layout = QVBoxLayout(w);layout.addWidget(QLabel(title), alignment=Qt.AlignCenter)
    layout.addWidget(QPushButton("Настоящее окно приложения"), alignment=Qt.AlignCenter)
    w.resize(720,450);w.move(150,90);w.show();windows.append(w);return w

def run():
    loaded = bus("/Effects", "org.kde.kwin.Effects.loadEffect", EFFECT_ID)
    if loaded != "true":
        app.exit(2);return
    preview_when_ready()

def preview_when_ready():
    state = bus("/WinMascot", "org.kde.WinMascot.status")
    if "sprites=47;" not in state:
        QTimer.singleShot(100, preview_when_ready)
        return
    bus("/WinMascot", "org.kde.WinMascot.preview")
    for delay, name in [(500,"preview-catch"),(1700,"preview-throw"),(2900,"preview-unfold"),(3700,"preview-settled")]:
        QTimer.singleShot(delay, lambda name=name:capture(name))
    QTimer.singleShot(4300, real_test)

def real_test():
    bus("/WinMascot", "org.kde.WinMascot.status")
    make_window("WinMascot — real app window")
    for delay,name in [(650,"real-catch"),(1900,"real-throw"),(3100,"real-unfold"),(4200,"real-settled")]:
        QTimer.singleShot(delay,lambda name=name:capture(name))
    QTimer.singleShot(4500, interruption_test)

def interruption_test():
    bus("/WinMascot", "org.kde.WinMascot.status")
    transient = make_window("WinMascot — close mid-flight")
    QTimer.singleShot(350, transient.close)
    QTimer.singleShot(650, lambda:bus("/WinMascot", "org.kde.WinMascot.status"))
    QTimer.singleShot(900, lambda:make_window("WinMascot — rapid A"))
    QTimer.singleShot(1200, lambda:make_window("WinMascot — rapid B"))
    QTimer.singleShot(5600, finish)

def finish():
    bus("/WinMascot", "org.kde.WinMascot.status")
    capture("final-cleanup")
    QTimer.singleShot(1000, unload)

def unload():
    bus("/Effects", "org.kde.kwin.Effects.unloadEffect", EFFECT_ID)
    (BUILD/"test-results.json").write_text(json.dumps(results,indent=2))
    app.quit()

QTimer.singleShot(1300, run)
QTimer.singleShot(26000, lambda:app.exit(3))
sys.exit(app.exec())
