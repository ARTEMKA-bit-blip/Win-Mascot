#!/usr/bin/env python
# SPDX-License-Identifier: MIT
"""Regression checks inside tools/test-kwin.sh's virtual KWin, not the real desktop."""
import json,os,re,subprocess,sys,traceback
from pathlib import Path
from PySide6.QtWidgets import QApplication,QWidget
from PySide6.QtCore import QTimer
ROOT=Path(__file__).resolve().parents[1]
BUILD=Path(os.environ.get('WIN_MASCOT_BUILD_DIR', ROOT/'build')).resolve()
EFFECT_ID=(BUILD/'effect-id.txt').read_text().strip()
app=QApplication([]);app.setQuitOnLastWindowClosed(False)
windows=[];checks=[]

def call(path,method,*args):
    p=subprocess.run(['qdbus6','org.kde.KWin',path,method,*args],capture_output=True,text=True,timeout=5)
    assert p.returncode==0,p.stderr
    return p.stdout.strip()
def probe(method,*args):return call('/WinMascotSwitcherProbe','org.kde.WinMascotSwitcherProbe.'+method,*args)
def status():
    raw=call('/WinMascot','org.kde.WinMascot.status')
    print(raw,flush=True)
    return {k:int(v) for k,v in re.findall(r'(active|started|completed|switcher)=(\d+)',raw)}
def check(ok,name):
    assert ok,name
    checks.append(name);print('PASS',name,flush=True)
def later(ms,fn):
    def run():
        try:fn()
        except Exception:
            traceback.print_exc();(BUILD/'switching-results.json').write_text(json.dumps({'passed':checks,'failed':True},indent=2));app.exit(1)
    QTimer.singleShot(ms,run)
def window(title):
    w=QWidget();w.setWindowTitle(title);w.resize(640,380);w.show();windows.append(w);return w

def start():
    for name in [EFFECT_ID,'win-mascot-switcher-probe']:
        check(call('/Effects','org.kde.kwin.Effects.loadEffect',name)=='true','load '+name)
    probe('showInternalWindow');later(250,internal_check)
def internal_check():
    check('internal=1' in probe('state','WinMascot internal switcher regression'),'probe is an actual internal KWin window')
    check(status()['started']==0,'internal switcher window never starts WinMascot')
    probe('hideInternalWindow');probe('openSwitcher');window('WinMascot suppressed during AltTab');later(250,switcher_check)
def switcher_check():
    s=status();check(s['started']==0 and s['switcher']==1,'new windows suppressed while switcher is open')
    probe('closeSwitcher');window('WinMascot ordinary launch');later(250,ordinary_check)
def ordinary_check():
    s=status();check(s['started']==1 and s['active']==1,'ordinary app launch still animates')
    probe('openSwitcher');later(80,cancel_check)
def cancel_check():
    s=status();check(s['active']==0 and s['started']==1,'AltTab immediately cancels in-flight animation')
    check(probe('state','WinMascot ordinary launch')=='opacity=1; identity=1; internal=0','cancellation restores actual window opacity and transform')
    probe('closeSwitcher')
    windows[0].raise_();windows[0].activateWindow();later(100,activate_again)
def activate_again():
    windows[1].raise_();windows[1].activateWindow();later(100,activation_check)
def activation_check():
    check(status()['started']==1,'switching between existing apps does not animate')
    window('WinMascot launch after AltTab');later(4400,complete_check)
def complete_check():
    s=status();check(s['started']==2 and s['completed']==1 and s['active']==0 and s['switcher']==0,'new app after switching completes normally')
    check(probe('state','WinMascot launch after AltTab')=='opacity=1; identity=1; internal=0','completed window is fully restored')
    call('/Effects','org.kde.kwin.Effects.unloadEffect','win-mascot-switcher-probe')
    call('/Effects','org.kde.kwin.Effects.unloadEffect',EFFECT_ID)
    (BUILD/'switching-results.json').write_text(json.dumps({'passed':checks,'failed':False},indent=2))
    app.quit()

later(1000,start)
later(15000,lambda: (_ for _ in ()).throw(TimeoutError('switching test timed out')))
sys.exit(app.exec())
