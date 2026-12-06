# Emberfall

A small top-down action RPG written in C++20 with [SFML 3](https://www.sfml-dev.org/).
Hold the glade against a rising tide of slimes: each wave brings more of them,
blue slimes are quicker and tougher, and every fifth wave a Slime King joins in.

All the art (the hero, the slimes, the hearts and the meadow) is drawn in code
at startup, and every game generates a new map, so the repository has no image
files.

## Controls

| Input | Action |
| --- | --- |
| WASD or arrow keys | Move |
| Space or left mouse button | Swing the sword |
| Esc or P | Pause and resume |
| Enter | Start a game, or try again after falling |

Slimes sometimes drop a heart, which restores one point of health when you are
hurt. The Slime King always drops one.

## Building

You need a C++20 compiler, CMake 3.22 or newer, and SFML 3. On Kali, and other
distributions that already package SFML 3:

    sudo apt install g++ cmake libsfml-dev

If your distribution still ships SFML 2, build SFML 3 from source first. Then:

    cmake -S . -B build
    cmake --build build -j
    ./build/emberfall

The game uses a common system font (DejaVu Sans, Liberation Sans, Noto Sans or
Arial). To use another one, save it as `assets/font.ttf` and start the game
from the repository root.

## License

MIT, see `LICENSE`.

## Layout

| Path | Contents |
| --- | --- |
| `src/Game.*` | Window, main loop and the stack of game states |
| `src/States/` | Main menu, gameplay, pause and game-over screens |
| `src/Entities/` | The `Entity` base class, the `Player` and the slimes (`Enemy`) |
| `src/Components/` | Movement, animation, hitbox and health components |
| `src/World/TileMap.*` | Map generation, collision, and the path-finding the slimes follow |
| `src/Graphics/SpriteFactory.*` | The pixel art, drawn in code |
| `src/UI/Button.*` | Menu buttons |
| `src/Resources.*` | Font lookup |
