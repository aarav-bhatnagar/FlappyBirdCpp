# Flappy Bird (C++ / SFML)

A Flappy Bird clone written in modern C++ using **SFML 3.1**, built from scratch in **one day** as a project to learn C++.

| Start screen | In game | Game over |
|:---:|:---:|:---:|
| <img width="300" alt="image" src="https://github.com/user-attachments/assets/7daa3e93-1ce3-4dc4-982f-4dbc6d6dfcf6" /> | <img width="300" alt="image" src="https://github.com/user-attachments/assets/c647f7c6-25d1-4309-94b8-0414d4dacd54" /> | <img width="300" alt="image" src="https://github.com/user-attachments/assets/94fc8c5f-5ec1-4b8b-baed-c8a058b98086" /> |

---

## Play it

No build needed. Go to the **[Releases](../../releases/latest)** page, download `FlappyBird.zip`, extract it and run `flappy.exe`.

> Keep `flappy.exe` in the same folder as the DLLs and the `images` and `fonts` folders.
>
> Windows may show *"Windows protected your PC"* because the exe is unsigned. Click **More info → Run anyway**.
> If you see a `VCRUNTIME140.dll` error, install the [Microsoft Visual C++ Redistributable (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe).

### Controls

| Input | Action |
|---|---|
| `Space` / Left click | Flap, start, restart |
| `Esc` | Quit |

---

## Features

- **Physics**: gravity acceleration, terminal velocity and an impulse-based jump
- **Bird rotation** that follows vertical velocity, smoothed with exponential easing
- **Procedurally generated pipes** with random gap heights
- **Collision detection** using a rotation-independent, shrunk hitbox for fairer hits
- **Game states** (`Waiting`, `Playing`, `GameOver`) using an `enum class`
- Bobbing idle animation on the start screen
- Frame-rate independent movement using delta time (`sf::Clock`)
- Restart delay so a late flap doesn't skip the game over screen

---

## How it works

The game runs a standard game loop: **handle events → update → draw**.

```
velocity += gravity * dt                       // accelerate
velocity  = min(velocity, terminalVelocity)    // cap fall speed
y        += velocity * dt                      // move

targetAngle = clamp(k * velocity, θmin, θmax)
angle      += (targetAngle - angle) * (1 - e^(-λ·dt))   // smooth rotation
```

A flap sets `velocity = -jumpVelocity`. All tuning values live in the `Settings` namespace at the top of `main.cpp`.

---

## Building from source

**Requirements:** Windows (64-bit), MSVC (Visual Studio Build Tools), [SFML 3.1.0](https://www.sfml-dev.org/download/) for *Visual C++ 17 (2022) 64-bit*.

1. Extract SFML into `external/SFML-3.1.0/`.
2. From an **x64 Native Tools Command Prompt**, in the project folder:
   ```
   cl /std:c++17 /EHsc /W4 /MD src\main.cpp /Fe:flappy.exe /I external\SFML-3.1.0\include /link /LIBPATH:external\SFML-3.1.0\lib sfml-graphics.lib sfml-window.lib sfml-system.lib
   ```
3. Copy `sfml-graphics-3.dll`, `sfml-window-3.dll` and `sfml-system-3.dll` from `external/SFML-3.1.0/bin` next to `flappy.exe`.
4. Run `flappy.exe`.

In VS Code, the included `.vscode/tasks.json` builds with **Ctrl+Shift+B**.

### Project structure

```
FlappyBirdC++/
├── src/
│   └── main.cpp        # the whole game
├── images/             # sprites and background
├── fonts/              # 04B_19 font
├── external/           # SFML (not committed)
└── .vscode/tasks.json  # build task
```

---

## Credits

- Original game: *Flappy Bird* by Dong Nguyen (.GEARS). Sprites and logo belong to their original owners and are used here for non-commercial learning purposes only.
- Font: *04B_19* by Yuji Oshimoto.
- Library: [SFML](https://www.sfml-dev.org/).
