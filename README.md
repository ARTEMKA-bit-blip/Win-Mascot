![Demo](assets/preview/demo.gif)

# Win Mascot - Anime Desktop Mascot & Window Opening Animation

Win Mascot is an open-source anime desktop mascot and application launch animation effect for KDE Plasma 6 on Wayland, written in native C++ for the KWin compositor.

When you open an application, your character catches its icon and throws it into the newly opening window, bringing your Linux desktop to life.

Unlike traditional desktop companions such as Shimeji or Desktop Mate, Win Mascot integrates directly into window-opening animations without external overlays or modified shortcuts.

Supports customizable character sprites. Developed on Arch Linux / CachyOS.

[Русская версия ↓](#русская-версия)

## About the demo

My Mimi animation uses just **4 source screenshots spread across 47 frames**
(roughly 50). Some poses repeat, so the character's movement can look stepped.
You can make a smoother animation with more distinct poses and in-between drawings.

Mimi is my personal setup shown in the GIF. Her sprite pack is not included.
You can use your own character; the project includes a separate default pack
so it runs without downloading artwork.

## Requirements

- KDE Plasma **Wayland** session; standalone X11 is not supported.
- Tested with **KWin 6.8.3**, **Qt 6.12.1**, GCC 16.2.1.
- C++23, CMake 3.27+ and Ninja.

This effect uses KWin's private API. Rebuild it after updating KWin;
other KWin versions may need code changes.

Install dependencies on Arch Linux / CachyOS:

```sh
sudo pacman -S --needed base-devel git cmake ninja extra-cmake-modules pkgconf \
  plasma-workspace kwin qt6-base qt6-declarative qt6-tools \
  kconfig kcoreaddons kwindowsystem kpackage python \
  wayland libdrm libepoxy vulkan-headers vulkan-icd-loader libx11
```

## Install and run

```sh
git clone https://github.com/ARTEMKA-bit-blip/Win-Mascot.git
cd Win-Mascot
cmake --workflow --preset release
cmake --install build
~/.local/bin/win-mascotctl enable
```

If you downloaded the repository as a ZIP, open a terminal in the extracted
folder and start with the `cmake` commands.

Preview: **Meta+Shift+M**, or:

```sh
~/.local/bin/win-mascotctl preview
```

Disable:

```sh
~/.local/bin/win-mascotctl disable
```

Installation goes into `~/.local`. Enabling the effect does not restart KWin
or close your windows. Disable an older separately installed Mimi effect in
Desktop Effects before enabling this one.

## Customization

### Your own sprites

Prepare **47 PNG files**:

- **640 × 640 pixels**, transparent background, **8-bit RGBA**.
- Names: **`frame_000.png` … `frame_046.png`**, with no gaps or extra PNGs.
- Keep the same canvas size, character scale and alignment in every frame.
- Order: **000–010 catch → 011–022 wind-up → 023–034 throw → 035–046 finish**.
- Icon contact points, as fractions of the canvas: catch `(0.09, 0.54)`,
  wind-up `(0.26, 0.23)`, throw `(0.25, 0.27)`. Align the hand accordingly;
  the effect mirrors the character automatically for the opposite direction.

Create the pack directory:

```sh
mkdir -p "$HOME/.local/share/win-mascot/sprites"
```

Save your 47 PNGs there, then run from the repository folder:

```sh
python tools/validate_assets.py "$HOME/.local/share/win-mascot/sprites"
~/.local/bin/win-mascotctl configure --sprites-dir "$HOME/.local/share/win-mascot/sprites"
```

If enabled, the effect reloads its sprites; no recompilation or desktop restart is needed.
To return to the included pack:

```sh
~/.local/bin/win-mascotctl configure --default-sprites
```

An optional `WIN_MASCOT_SPRITE_DIR` environment variable is also supported;
it must be set in KWin's environment. The configured directory takes priority.
Unset that variable to use the included pack after resetting the configuration.

### Speed and size

```sh
~/.local/bin/win-mascotctl configure --duration 1500 --height 300
~/.local/bin/win-mascotctl configure --no-center-windows
```

`--duration`: **600–4000 ms**; lower is faster. `--height`: **160–600 logical pixels**.

The icon and window follow KWin's render frames. More distinct character drawings
make the poses smoother; repeating four images does not create new poses.
The current format supports 47 images. More frames require changes to the C++
frame count, atlas and phase mapping, followed by a rebuild.

### Let a coding agent prepare the pack

Give Codex, Claude Code, Cursor or another agent the repository and your artwork,
then use this prompt:

```text
Prepare a sprite pack for this Win Mascot repository.
Use the artwork attached to this request. If none is attached, ask me for it.
Save the pack to: ~/.local/share/win-mascot/sprites/

Read README.md, src/winmascot.cpp and tools/validate_assets.py.
Slice/adapt my artwork into exactly 47 transparent 640×640, 8-bit RGBA PNGs,
named frame_000.png through frame_046.png. Keep consistent scale and alignment.
Map the poses to catch, wind-up, throw and finish using the documented ranges
and hand anchors. Preserve distinct in-between poses where available.
If drawings are missing, explain what is needed rather than calling duplicates
new poses. Validate the pack and show me a contact sheet outside its PNG folder.
Give me the command to select it. Preserve my original artwork and repository;
do not reload effects, restart KWin or close windows.
```

## Credits & Disclaimer

**MIT covers the source code, scripts, QML and documentation.** The included
default artwork and its contact sheet are **CC0-1.0**; see
`assets/default/CC0-1.0.txt`.

**Mimi in the demo belongs to artist Typh.** Her original PNG sprite pack and
source storyboard are not included. MIT does not grant rights to Mimi or the
artwork shown in the recording. Permission to publish that artwork must be
obtained separately. This project is not affiliated with Typh or KDE.

---

## Русская версия

**Win Mascot** — C++ эффект открытия окон для **KDE Plasma / Wayland** на
**Arch Linux и CachyOS**. Маскот ловит значок приложения и бросает его,
разворачивая в настоящее окно.

**Мими в GIF сделана из 4 исходных скриншотов, разложенных на 47 кадров**
(примерно 50). Поэтому некоторые позы повторяются. Со своим персонажем и
промежуточными рисунками можно сделать анимацию плавнее. PNG-пак Мими не входит
в репозиторий.

### Как установить

Нужен сеанс **Wayland**. Установи зависимости, скачай проект и собери его:

```sh
sudo pacman -S --needed base-devel git cmake ninja extra-cmake-modules pkgconf \
  plasma-workspace kwin qt6-base qt6-declarative qt6-tools \
  kconfig kcoreaddons kwindowsystem kpackage python \
  wayland libdrm libepoxy vulkan-headers vulkan-icd-loader libx11
git clone https://github.com/ARTEMKA-bit-blip/Win-Mascot.git
cd Win-Mascot
cmake --workflow --preset release
cmake --install build
~/.local/bin/win-mascotctl enable
```

Предпросмотр — **Meta+Shift+M**. Отключение:

```sh
~/.local/bin/win-mascotctl disable
```

Проверено с **KWin 6.8.3**; после обновления KWin нужна пересборка.
Если старый эффект Mimi уже включён, сначала отключи его в эффектах рабочего стола.

### Как поставить своего персонажа

Подготовь **47 прозрачных PNG 640×640, 8-bit RGBA**, с именами
`frame_000.png`…`frame_046.png`. Фазы: **000–010 ловля, 011–022 замах,
023–034 бросок, 035–046 завершение**. Размер и положение персонажа на холсте
должны совпадать между кадрами.

Создай папку командой `mkdir -p "$HOME/.local/share/win-mascot/sprites"`,
положи туда свои 47 PNG и выполни:

```sh
~/.local/bin/win-mascotctl configure --sprites-dir "$HOME/.local/share/win-mascot/sprites"
~/.local/bin/win-mascotctl configure --duration 1500 --height 300
```

Перезапуск рабочего стола не нужен. `--duration` задаёт длительность в мс,
`--height` — высоту персонажа. Для подготовки спрайтов можно дать агенту
готовый промпт из раздела **Let a coding agent prepare the pack** выше.

Код — **MIT**. Персонаж **Mimi принадлежит Typh**; лицензия проекта не даёт
прав на её изображения. Свои спрайты можно подключить без изменения исходников.
