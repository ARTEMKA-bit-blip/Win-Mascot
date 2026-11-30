![Demo](assets/preview/demo.gif)

# Win Mascot

A native C++ window-opening animation for **KDE Plasma on Wayland**, developed
on **Arch Linux / CachyOS**. A small character catches an application's icon,
throws it, and unfolds it into the application's actual live window.

The repository ships an **original geometric mascot**, ready to use without
external downloads. No Mimi/Typh sprites or original storyboards are included.
The GIF above shows the author's **personal Mimi setup**, not the bundled
character. Its animation is based on **only four source screenshots**, arranged
across the **47 frame slots** expected by the effect (roughly 50 frames).
Repeated poses can make the character look stepped even while the icon and
window move smoothly. This is a limitation of that demo's artwork, not a limit
on how many distinct poses your replacement pack can contain.

You can create a smoother sequence with up to **47 distinct drawings** using
the current format. The bundled geometric pack is a separate, ready-to-use
example; [view its sprite sheet](assets/preview/default-pack.png).

## Compatibility

- **Required desktop/compositor:** KDE Plasma 6 with `kwin_wayland`.
- **Display protocol:** Wayland. XWayland applications can be animated inside
  that session. A standalone X11/KWin-X11 session is **not supported**.
- **Tested native API:** KWin **6.8.3**, Qt **6.12.1**, KDE Frameworks **6.32.0**.
- **Compiler:** C++23; tested with GCC 16.2.1. CMake 3.27+ and Ninja are used.
- A working hardware-accelerated KWin renderer is required. No NVIDIA-specific
  code or CUDA dependency is used.

The implementation uses **KWin's private C++ API**. It is not an ABI-stable,
portable plug-in for every Plasma version. Rebuild after KWin updates; newer
KWin versions may require source changes. The activation helper checks the
exact KWin version used for the build before loading its native library.

## Dependencies on Arch Linux / CachyOS

Arch includes development headers in its normal packages; there are no separate
`-dev` packages for the dependencies below.

| Purpose | Packages |
| --- | --- |
| Desktop and native compositor API | `plasma-workspace`, `kwin` |
| Qt Core, Gui, Widgets, DBus, Concurrent; QML/Quick | `qt6-base`, `qt6-declarative` |
| KDE configuration, plug-in and window-system interfaces | `kconfig`, `kcoreaddons`, `kwindowsystem` |
| Activation/configuration tools | `qt6-tools` (`qdbus6`), `kconfig` (`kreadconfig6`, `kwriteconfig6`), `kpackage` |
| Build and validation | `base-devel`, `git`, `cmake`, `ninja`, `extra-cmake-modules`, `pkgconf`, `python` |
| KWin's exported build-interface dependencies | `wayland`, `libdrm`, `libepoxy`, `vulkan-headers`, `vulkan-icd-loader`, `libx11` |
| Optional isolated integration tests | `pyside6`, `spectacle`, `qt6-wayland` |

Install the required packages on an up-to-date system:

```sh
sudo pacman -S --needed base-devel git cmake ninja extra-cmake-modules pkgconf \
  plasma-workspace kwin qt6-base qt6-declarative qt6-tools \
  kconfig kcoreaddons kwindowsystem kpackage python \
  wayland libdrm libepoxy vulkan-headers vulkan-icd-loader libx11
```

Several of these are already installed with Plasma. `libx11` is an exported
KWindowSystem build dependency; it does not mean an X11 desktop is supported.
Pillow is **not** a build/runtime dependency: the one-off sprite generator was
removed after generating the bundled PNG files.

## Build, install and run

Replace `YOUR_USERNAME` with the GitHub account that hosts your repository:

```sh
git clone https://github.com/YOUR_USERNAME/win-mascot.git
cd win-mascot
```

Configure, compile and run the noninteractive checks with **one command**:

```sh
cmake --workflow --preset release
```

The `release` preset installs to the current user's `~/.local`. Install and
explicitly enable the effect from a running Plasma Wayland session:

```sh
cmake --install build
~/.local/bin/win-mascotctl enable
```

Installation does not automatically change the running desktop. Enabling or
reloading this effect does not restart KWin or close application windows. If
an older, separately installed Mimi effect is enabled, disable it in Desktop
Effects first so two mascots do not animate the same window.

For conventional CMake commands or a different build directory:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
cmake --install build
```

The generated KWin package lives in `build/package/`. Sprite paths are resolved
relative to its QML entry point (`contents/ui/assets/default/`), not relative
to your checkout, username, or working directory. Hashed package/module names
prevent stale QML/native-type caches during updates.

Preview, inspect or disable:

```sh
~/.local/bin/win-mascotctl preview
~/.local/bin/win-mascotctl status
~/.local/bin/win-mascotctl disable
```

The default preview shortcut is **Meta+Shift+M**. It can be reassigned in KDE's
shortcut settings. Existing-window activation and Alt+Tab do not start a new
launch animation; opening the switcher cancels an in-flight launch animation
and restores the application's original transform and opacity.

## Arch package

From this checkout:

```sh
makepkg -si
win-mascotctl enable
```

This is a **local-checkout PKGBUILD**, not a URL-based AUR release recipe. Its
local input list and SHA-256 hashes cover the shipped runtime/build inputs. It
reconstructs the source tree in makepkg's staging directory. By default its
work area is under `pkg/makepkg/`, so `makepkg --cleanbuild` cannot delete the
repository's real `src/` directory. A separately configured `BUILDDIR` is
respected. Do not run `makepkg` as root.

The resulting package installs under `/usr` and records an exact KWin-version
dependency because the native API is private. After updating KWin, rebuild and
reinstall the package before enabling it. Change the placeholder `url` in
`PKGBUILD` to your actual repository URL before publishing. If you modify any
listed source/asset file, update the corresponding entry in `_local_sha256sums` using `sha256sum`.
The local-checkout recipe verifies these hashes in `prepare()` before copying
inputs; it deliberately uses no downloadable `source` entries.

To remove a pacman-managed installation:

```sh
win-mascotctl disable
sudo pacman -R win-mascot
```

## Customization

### Customizing the mascot and animations

Bring your own character, sprite sheet or PNG sequence. The current loader
expects **47 files**, not 50: use `frame_000.png`–`frame_046.png`, as described
below. Repeating four poses across those files does not create 47 unique poses;
for more fluid character motion, draw or generate additional in-between poses.

KWin drives the animation at the compositor's render cadence. The sprite pack
does not have a separate 30/60 FPS setting: `--duration` sets the overall timing,
and each phase selects its pose from the fixed sequence. A display rendering
at 60 FPS can therefore show smooth window movement while a sparsely drawn
character still changes pose in visible steps. To support more than 47 drawings,
the frame count, atlas layout and phase mapping in C++ must be updated and rebuilt.

### Animation parameters

```sh
win-mascotctl configure --duration 1500 --height 300
win-mascotctl configure --no-center-windows
```

- `--duration`: **600–4000 milliseconds**; a smaller value is faster.
- `--height`: **160–600 logical pixels**, additionally bounded by the output.
- `--center-windows` / `--no-center-windows`: whether newly opened, movable,
  untiled and non-maximized windows are centered. The default is enabled.

The helper writes only this effect's group in `kwinrc` and reloads the effect
if it is already active. It does not restart KWin or the application. The
existing fade/trajectory phase proportions stay fixed when duration changes.

### Use your own sprite pack

Provide **exactly 47 PNG files** with the following contract:

- Each image is **640 × 640 pixels**, **8-bit RGBA**, with a transparent canvas.
  Export an RGBA PNG even when some frames happen to be entirely opaque.
- Name them **`frame_000.png` through `frame_046.png`**, zero-padded and without
  gaps. There must be no other `.png` files in the selected folder.
- Keep the character's registration point, scale and canvas placement consistent
  between frames. Do not independently crop each frame to its opaque bounds.
- Ordering: `000–010` catch; `011–022` wind-up; `023–034` throw;
  `035–046` follow-through/fade. File count, atlas grid and phase ranges are
  currently fixed in C++; changing them requires a code update and rebuild.
- The unmirrored icon's hand anchors are approximately `(0.09, 0.54)`,
  `(0.26, 0.23)`, `(0.25, 0.27)` of the 640-pixel canvas. Place the corresponding
  hand/contact point there, or adjust `hand()` calls in `src/winmascot.cpp`.
  Rightward launches mirror the character and anchors automatically.
- Use only artwork you created or have permission to redistribute.

Keep a custom pack **outside the repository**, for example:

```text
~/.local/share/win-mascot/my-character/
  frame_000.png
  frame_001.png
  ...
  frame_046.png
```

Validate and select it without rebuilding (use `~/.local/bin/win-mascotctl`
if that directory is not on your `PATH`):

```sh
python tools/validate_assets.py "$HOME/.local/share/win-mascot/my-character"
win-mascotctl configure --sprites-dir "$HOME/.local/share/win-mascot/my-character"
```

The configuration command reloads this effect if it is enabled. There is no
separate mascot daemon to restart, and KWin/application windows remain running.
If the effect is disabled, enable it with `win-mascotctl enable` when ready.

Return to the bundled pack:

```sh
win-mascotctl configure --default-sprites
```

The lookup priority is: **`SpriteDirectory` in this effect's config →
`WIN_MASCOT_SPRITE_DIR` in KWin's environment → bundled `assets/default/`**.
The environment variable must be present when KWin starts; exporting it in an
unrelated terminal does not modify an already running compositor. The per-effect
setting above is the recommended way to change packs in a running session.
Unset an existing environment override if you want the bundled pack selected.

For a different default pack in a fork, replace the files in `assets/default/`,
keep the same naming/dimensions, update its license and checksums, then rebuild.
CMake includes sprite contents in the build identity. No original Mimi sprite
is required at runtime.

### Ask a coding agent to prepare a pack

Give your agent this repository and the path to artwork you own or may use,
then paste the following prompt. Replace both paths before sending it:

```text
Prepare a custom sprite pack for this Win Mascot checkout.
Input artwork: /absolute/path/to/my-artwork
Output folder: ~/.local/share/win-mascot/my-character

Read README.md, src/winmascot.cpp, tools/validate_assets.py and the default
pack first. Work in the output folder; preserve the input artwork, bundled
assets, source code and running desktop.

Create exactly 47 transparent 640 x 640, 8-bit RGBA PNG files named
frame_000.png through frame_046.png. Slice a sheet or adapt an existing
sequence, preserving aspect ratio, consistent scale and a stable registration
point. Map frames 000-010 to catch, 011-022 to wind-up, 023-034 to throw,
and 035-046 to follow-through/fade. Follow the hand/contact anchors described
in README.md and implemented in C++.

For smoother motion, preserve distinct in-between drawings where available.
Do not describe duplicated poses as newly drawn frames or claim that renaming
four poses makes the character animate at 60 unique frames per second. If the
input cannot supply the motion, explain what additional artwork is needed.

Run tools/validate_assets.py on the result, create a contact sheet outside the
runtime sprite folder, and report the number of distinct poses. Show me the
preview and the exact win-mascotctl configure --sprites-dir command. Do not
activate/reload effects, restart KWin, close windows or modify the repository.
```

Review the contact sheet, then apply the pack using the command the agent gives
you. Slicing, padding and renaming can be automated; convincing new in-between
poses still require suitable artwork or a separate drawing/generation step.

## Performance and validation

- Animation updates follow KWin's render frames instead of a free-running timer.
- PNG decoding and atlas assembly run once in a worker at effect startup.
- A retained atlas changes UV coordinates instead of uploading every pose again.
- Repaints cover old/new animated bounds; there is no forced full-screen repaint.
- The persistent RGBA atlas uses approximately **75.5 MiB** per rendering device,
  in addition to its CPU-side image. This cache is bounded, not zero-cost.
- The loader has 47 frame slots; the number of distinct poses depends on your
  pack. Render synchronization does not invent additional drawings. A hardware
  texture upload may occur on first use.

Basic validation does not connect to your running KWin:

```sh
ctest --test-dir build --output-on-failure
```

Optional integration checks use a **separate virtual KWin and session bus**:

```sh
sudo pacman -S --needed pyside6 spectacle qt6-wayland
./tools/test-kwin.sh build switching
./tools/test-kwin.sh build animation
```

They create only isolated test windows and test output inside the build tree.
They do not install/enable the package on your actual desktop. The test-only
C++ probe in `src/testing/` is not built or installed with the normal plug-in.

## Credits & Disclaimer

**MIT applies to the source code, scripts, QML and documentation only.** The
original generated geometric sprites and their preview are separately supplied
under **CC0-1.0**; see `assets/default/CC0-1.0.txt`.

**Mimi**, the character shown in the personal demo GIF above, belongs to artist
**Typh** ([source video](https://www.youtube.com/watch?v=CmiGUsOmmd0)). The
original Mimi PNG sprite pack and source storyboards are **not bundled**;
the recorded demo is separate from the default runtime assets. MIT grants no license to Typh's character or
artwork, including the character depicted in the demo. Obtain the artist's
permission before publicly distributing a demo that uses Mimi. See [CREDITS.md](CREDITS.md).

This project is not affiliated with Typh, KDE, Arch Linux or CachyOS. Qt/KWin
and other dependencies retain their own licenses; their library binaries are
not bundled in the repository.

## Кратко по-русски

**Win Mascot** — нативный C++ эффект открытия окон для KDE Plasma / Wayland
на Arch Linux и CachyOS. Персонаж ловит значок приложения, бросает его, после
чего значок разворачивается в настоящее окно. Отдельный X11-сеанс не поддерживается.
Проверено с KWin 6.8.3; после обновления KWin нужна пересборка.

### Установка и запуск

Установи пакеты командой `sudo pacman -S --needed ...` из английского раздела
**Dependencies**, затем скачай репозиторий. Замени `YOUR_USERNAME` на владельца
репозитория:

```sh
git clone https://github.com/YOUR_USERNAME/win-mascot.git
cd win-mascot
cmake --workflow --preset release
cmake --install build
~/.local/bin/win-mascotctl enable
```

Альтернатива после установки зависимостей: `makepkg -si`, затем
`win-mascotctl enable`. Предпросмотр — **Meta+Shift+M**, отключение —
`win-mascotctl disable`. Если команда не найдена, используй полный путь
`~/.local/bin/win-mascotctl`. Старый отдельно установленный эффект Mimi нужно
сначала отключить в настройках эффектов рабочего стола.

### Свой персонаж и плавность

Мими в GIF — личный пак автора, построенный всего на **четырёх исходных
скриншотах**, разложенных на **47 кадров** — примерно 50. Повторение поз может
выглядеть ступенчато. Можно сделать более плавный пак с промежуточными рисунками:
текущая версия поддерживает до 47 различных изображений. Частота отрисовки KWin
сама по себе не добавляет новые позы.

Для замены нужны ровно **47 прозрачных PNG, 640×640, 8-bit RGBA** с именами
`frame_000.png`…`frame_046.png`. Фазы: 000–010 — ловля, 011–022 — замах,
023–034 — бросок, 035–046 — завершение. Сохраняй одинаковые размер и положение
персонажа на холсте. Положи пак, например, в
`~/.local/share/win-mascot/my-character/`, затем выполни:

```sh
python tools/validate_assets.py "$HOME/.local/share/win-mascot/my-character"
~/.local/bin/win-mascotctl configure --sprites-dir "$HOME/.local/share/win-mascot/my-character"
~/.local/bin/win-mascotctl configure --duration 1500 --height 300
```

`--duration` — длительность 600–4000 мс, `--height` — высота 160–600 логических
пикселей. Конфигуратор перезагружает только включённый эффект; перезапуск KWin,
ОС или приложений не нужен. Вернуть комплектный пак можно командой
`win-mascotctl configure --default-sprites`.

В английском разделе **Ask a coding agent to prepare a pack** есть готовый
промпт для Codex, Claude Code, Cursor и других агентов: укажи путь к своим
рисункам, получи подготовленный пак, проверь раскадровку и подключи его.
Простая нарезка или переименование четырёх поз не создаёт новых промежуточных
рисунков.

В комплекте — геометрический маскот под CC0; код — MIT. Мими в демо принадлежит
**Typh**, её PNG-пак и исходная раскадровка не входят в комплект. MIT не даёт прав
на этого персонажа или его изображения. Подробнее — **Credits & Disclaimer**.
