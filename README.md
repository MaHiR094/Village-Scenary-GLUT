# Village-Scenary-GLUT

An animated 2D village scene written in C++ with OpenGL and GLUT. It shows five seasons, a day and night cycle, moving objects and a looping sound for each season.

## Features

- **Five seasons:** summer, fall, monsoon, winter and spring
- **Day and night:** sunset and sunrise, with a changing sky, a moon and a darker scene at night
- **Animation:** flying birds, moving clouds, a car on the road and a boat on the river
- **Season effects:** falling leaves (fall), rain (monsoon), snow (winter), butterflies and flowers (spring)
- **Sound:** a separate looping track for each season, and a second summer track for night

## Controls

| Input | Action |
|---|---|
| `S` | Start sunset |
| `W` | Start sunrise |
| `U` | Summer (default) |
| `F` | Fall on / off |
| `M` | Monsoon on / off |
| `N` | Winter on / off |
| `P` | Spring on / off |
| Up arrow | Speed up the car |
| Down arrow | Slow down the car |
| Left click | Speed up the boat |
| Right click | Slow down the boat |

Turning a season off returns the scene to summer.

## Sound files

| Scene | File |
|---|---|
| Summer, day | `summer_day.wav` |
| Summer, night | `summer_night.wav` |
| Spring | `spring.wav` |
| Monsoon | `monsoon.wav` |
| Winter | `winter.wav` |

Fall uses the two summer tracks.

The `.wav` files are in `bin/Debug/`, next to the built `.exe`. For a Release build, copy them into `bin/Release/` too. If a file is missing, the program still runs without that sound.

## Requirements

- Windows (the sound uses the Windows `PlaySound` function)
- Code::Blocks with the MinGW compiler
- GLUT installed in MinGW

## How to run

1. Open `Village_Scene.cbp` in Code::Blocks.
2. Check that these libraries are listed under **Project > Build options > Linker settings**: `glut32`, `opengl32`, `glu32`, `winmm`, `gdi32`.
3. Go to **Project > Properties > Build targets** and set **Execution working dir** to `bin/Debug` for Debug and `bin/Release` for Release, so the program can find the sounds.
4. Press **F9** to build and run.

If Code::Blocks is not installed in `C:/Program Files/CodeBlocks`, update the include and library paths under **Build options > Search directories**.

## Project structure

```
Village-Scenary-GLUT/
├── main.cpp             Source code
├── Village_Scene.cbp    Code::Blocks project file
├── bin/Debug/           Built program and .wav sound files
├── obj/                 Object files
├── LICENSE
└── README.md
```

## License

Released under [CC0 1.0 Universal](LICENSE).
