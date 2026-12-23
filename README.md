# O Mago Perdido

[![C](https://img.shields.io/badge/language-C-A8B9CC?logo=c&logoColor=white)](jogo.c)
[![raylib](https://img.shields.io/badge/engine-raylib-black?logo=raylib&logoColor=white)](https://www.raylib.com/)
[![Windows | Linux](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-0078D6)](#getting-started)

**O Mago Perdido ("The Lost Wizard") is a top-down puzzle game in which a wizard finds his way
out through eleven rooms.** Each room opens when every button on its floor has a box pushed
onto it. Later rooms add portals that carry you across walls, ice that blocks the way and a
fire chest that lets you melt it. Finish the last room to see the ending and unlock a new
skin. The game is in Portuguese, and the settings menu switches it to English.

A team project written in C with [raylib](https://www.raylib.com/) in 2023 by Augusto Mattei
Grohmann, [Giovanni Paredes](https://github.com/Gigio2077) and
[João Gabriel Pereira](https://github.com/jGp34).

![Room 8: boxes, buttons, ice, a fire chest and a pair of portals](docs/screenshot.png)

## How to play

### Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` / arrows | Move |
| `Space` | Push the box in front of you one tile |
| `Z` | Standing on a portal: jump to its twin |
| `X` | Hold to breathe fire, once you have the fire chest |
| `R` | Restart the room |
| `Esc` | Settings menu |
| `Enter` | Confirm in menus |

### The rooms

| You see | It is |
|---|---|
| Wall | Solid. |
| Box | Pushed one tile at a time with `Space`. It won't move if a wall, ice or another box is behind it. |
| Button | A mark on the floor. When every button in the room has a box on it, you go on to the next room. |
| Portal | Portals come in pairs of the same color. Stand on one and press `Z` to jump to the other, unless something is on top of either one. |
| Ice cube | Solid, until you melt it. |
| Fire chest | Walk into it to gain fire for the rest of the room. Hold `X` to breathe fire forward and melt the ice in front of you. |

A box pushed off a button frees that button again, and `R` puts the whole room back as it
started.

### Menus and skins

The main menu has *Jogar* (play), *Config*, *Skins*, *Formatar Jogo* (reset), *Draw Grid* and
*Sair* (quit). `Esc` during a room opens *Config*: *Voltar* (back to the room), *Controles*,
*Draw Grid*, *Mutar/Desmutar Música* (music on or off), *Formatar Jogo*, *Sair do Jogo* and
*Idioma* (language), which switches the game between Portuguese and English.

Finish the eleventh room to unlock the **Skin Deus** (*God Skin*), a second look for the wizard
with its own music, then pick it in *Skins*. The unlock and your choice are kept in `skins.txt`,
so they survive closing the game. *Formatar Jogo* locks it again.

## How it works

```mermaid
flowchart LR
    A[Main menu] --> B[Intro]
    B --> C[Room]
    C -- "all buttons covered" --> D{Next room file?}
    D -- yes --> C
    D -- no --> E[Ending]
    E -- "Skin Deus unlocked" --> A
    C -- "Esc, Formatar Jogo" --> A
```

The game is split into three C files. [main.c](main.c) only opens the main menu,
[menu.c](menu.c) holds the menus, the controls screen and the skins, and [jogo.c](jogo.c) holds
the rooms: loading, drawing, pushing, teleporting, melting and the cutscenes. The game draws a
1600×896 picture, a grid of 50×28 tiles of 32 pixels, at 60 FPS. That picture is scaled to fit
the window, which can be resized and starts smaller on screens it wouldn't fit.

**Rooms are text files.** Each `salaN.txt` is that 50×28 grid drawn in characters, so you can
edit a room in any text editor. The middle of room 1, with the wizard (`I`) among four boxes
(`E`) and four buttons (`0`):

```
********************}{****************************
********************|*|***************************
********************|0<={*************************
******************}>*****|************************
++++++++++++++++++|**E+E0|++++++++++++++++++++++++
******************|0*EI}>*************************
******************<={*E|**************************
+++++++++++++++++++++|0|++++++++++++++++++++++++++
*********************<>***************************
```

| Character | Meaning |
|---|---|
| `*` | grass floor |
| `+` | stone floor |
| space | water, the scenery outside the walls |
| `I` | where the wizard starts |
| `E` | box |
| `0` | button |
| `G` | ice cube |
| `F` | fire chest |
| `W` `X` `Y` `Z` | portals: exactly two of each letter in use |
| `=` `{` `}` `<` `>` `\|` `-` | walls: plain, with an edge on either side, ends and side pieces |

The game starts at `sala0.txt` and opens the next number each time a room is cleared. When the
next file is missing, the ending plays, so adding `sala11.txt` adds a twelfth room.
[CONVENCAO.txt](CONVENCAO.txt) is the team's original key to these characters.

## Getting started

### Requirements

- A C compiler (GCC or MinGW).
- **[raylib](https://www.raylib.com/)**, the graphics and audio library. It was tested with
  raylib 5.0.

### Build and run

The game loads its rooms, images and sounds from the folder it runs in, so start it from the
repository folder.

**Linux**, with the [raylib release](https://github.com/raysan5/raylib/releases) unpacked in
`raylib/`:

```bash
gcc main.c menu.c jogo.c -Iraylib/include raylib/lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11 -o mago
./mago
```

**Windows**, with raylib installed for MinGW:

```bash
gcc main.c menu.c jogo.c -o mago.exe -lraylib -lopengl32 -lgdi32 -lwinmm
mago.exe
```

The game was first built with Code::Blocks on Windows, and
[OMagoPerdido.cbp](OMagoPerdido.cbp) is that project file.

## Project layout

```
main.c             starts the game
menu.c             main menu, settings, skins and the controls screen
jogo.c             the rooms: loading, drawing, boxes, portals, fire and ice, cutscenes
sala0-10.txt       the eleven rooms
CONVENCAO.txt      the team's key to the room characters
images/            tiles, sprites, skins, cutscenes and the controls screen in both languages
music/             menu, cutscene and skin music
sfx/               sound effects and voice lines
OMagoPerdido.cbp   Code::Blocks project
```

## Limitations

- **The voice lines are only in Portuguese.** The English option translates all the text and
  the controls screen, but not the recorded voices.
- **Settings are plain text files** (`skins.txt` and `idioma.txt`) written next to the game.
- **Two testing tools stayed in the game.** `P` skips the current room, and *Draw Grid* draws
  the tile grid, with `C` stepping through the solid tiles and printing them to the terminal.
- **The source is saved as Latin-1**, so the accents in its Portuguese comments may look broken
  in editors and on GitHub.

## License

The code is released under the [MIT License](LICENSE). Most of the art, music and sound effects
are not ours: they come from other authors and are not covered by it.
