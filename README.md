# Pong

A two-player Pong game written in C with [raylib](https://www.raylib.com/).

## Controls

| Action        | Player 1 (left) | Player 2 (right) |
|---------------|-----------------|------------------|
| Move up       | `W`             | `↑`              |
| Move down     | `S`             | `↓`              |
| Serve ball    | `Space`         | `Space`          |
| Quit          | `Esc`           | `Esc`            |

When a player misses, the other player scores a point. The ball then resets to the center and waits for `Space`. Each serve goes in a random direction.

## Building (Linux)

You need `gcc`, `make` and an internet connection for the first build (raylib is downloaded automatically).

```bash
# 1. Generate the build files (also downloads raylib the first time)
cd build
./premake5 gmake
cd ..

# 2. Build
make

# 3. Run
./bin/Debug/pong
```

For an optimized build, use `make config=release_x64` and run `./bin/Release/pong`.

## Project structure

```
src/main.c        the game
resources/        assets (images, sounds, ...)
build/            premake build setup (raylib is downloaded into build/external/)
```

## Credits

Built from the [raylib-quickstart](https://github.com/raylib-extras/raylib-quickstart) template by Jeffery Myers.
