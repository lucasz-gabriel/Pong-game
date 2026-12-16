# Pong Game 🏓

[English](#english) | [Português](#português)

![Pong gameplay](Pong.gif)

---

## English

The classic Pong game recreated using **C++** and **[raylib](https://www.raylib.com/)**. Play against a bot that follows the ball, and see who scores first!

### Features

- Single player against a bot
- Ball speeds up with every paddle hit
- Bounce angle depends on where the ball hits the paddle
- Score tracking
- Everything in a single file (`pong.cpp`)

### Controls

| Key | Action |
|---|---|
| `W` / `↑` | Move paddle up |
| `S` / `↓` | Move paddle down |
| `Space` | Serve the ball |
| `Esc` | Quit |

### Requirements

- A C++ compiler (g++)
- [raylib](https://www.raylib.com/)

On Windows, the official raylib installer already includes both raylib and the w64devkit compiler.

### Build and run

**Windows (MinGW / w64devkit):**

```bash
g++ pong.cpp -o pong.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./pong.exe
```

**Linux:**

```bash
g++ pong.cpp -o pong -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./pong
```

**macOS:**

```bash
g++ pong.cpp -o pong $(pkg-config --cflags --libs raylib)
./pong
```

> If your raylib is installed in a different folder, adjust the `-I` and `-L` paths.

### Tweaking difficulty

At the top of `pong.cpp` you can change:

- `botSpeed` — higher means a harder bot (try values close to `360`)
- `paddleSpeed` — your paddle speed
- `startSpeed` / `maxSpeed` — ball initial and maximum speed

### Credits

Made with [raylib](https://www.raylib.com/) by Ramon Santamaria (@raysan5).

---

## Português

O clássico jogo Pong recriado em **C++** com a biblioteca **[raylib](https://www.raylib.com/)**. Jogue contra um bot que segue a bola e veja quem pontua primeiro!

### Recursos

- Modo single player contra um bot
- A bola acelera a cada rebatida
- O ângulo da devolução depende de onde a bola bate na raquete
- Placar
- Tudo em um único arquivo (`pong.cpp`)

### Controles

| Tecla | Ação |
|---|---|
| `W` / `↑` | Sobe a raquete |
| `S` / `↓` | Desce a raquete |
| `Espaço` | Saca a bola |
| `Esc` | Sai do jogo |

### Requisitos

- Um compilador C++ (g++)
- [raylib](https://www.raylib.com/)

No Windows, o instalador oficial da raylib já inclui a biblioteca e o compilador w64devkit.

### Como compilar e rodar

**Windows (MinGW / w64devkit):**

```bash
g++ pong.cpp -o pong.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./pong.exe
```

**Linux:**

```bash
g++ pong.cpp -o pong -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./pong
```

**macOS:**

```bash
g++ pong.cpp -o pong $(pkg-config --cflags --libs raylib)
./pong
```

> Se a sua raylib estiver instalada em outra pasta, ajuste os caminhos de `-I` e `-L`.

### Ajustando a dificuldade

No começo do `pong.cpp` você pode mudar:

- `botSpeed`: quanto maior, mais difícil o bot (tente valores perto de `360`)
- `paddleSpeed`: velocidade da sua raquete
- `startSpeed` / `maxSpeed`: velocidade inicial e máxima da bola

### Créditos

Feito com [raylib](https://www.raylib.com/), criada por Ramon Santamaria (@raysan5).