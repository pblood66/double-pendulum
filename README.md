# Double Pendulum Simulator

A real-time double pendulum simulation written in C++ using [SFML 3](https://www.sfml-dev.org/). The motion is governed by the exact kinematic equations of a double pendulum system, making it a vivid demonstration of chaotic behaviour — tiny differences in starting angles lead to wildly different trajectories over time.

## Physics

The angular accelerations are derived from the Lagrangian equations of motion for a double pendulum (source: [MIT – Double Pendulum](https://web.mit.edu/jorloff/www/chaosTalk/double-pendulum/double-pendulum-en.html)):

$$\ddot{\theta}_1 = \frac{-g(2m_1+m_2)\sin\theta_1 - m_2 g\sin(\theta_1-2\theta_2) - 2\sin(\theta_1-\theta_2)\,m_2(\dot{\theta}_2^2 L_2 + \dot{\theta}_1^2 L_1\cos(\theta_1-\theta_2))}{L_1(2m_1+m_2-m_2\cos(2\theta_1-2\theta_2))}$$

$$\ddot{\theta}_2 = \frac{2\sin(\theta_1-\theta_2)\!\left(\dot{\theta}_1^2 L_1(m_1+m_2)+g(m_1+m_2)\cos\theta_1+\dot{\theta}_2^2 L_2\,m_2\cos(\theta_1-\theta_2)\right)}{L_2(2m_1+m_2-m_2\cos(2\theta_1-2\theta_2))}$$

Both equations are numerically integrated each frame using simple Euler integration with the real delta-time provided by SFML's clock.

## Project Structure

```
double-pendulum/
├── CMakeLists.txt              # Build configuration (fetches SFML automatically)
└── src/
    ├── main.cpp                # Window setup, event loop, pendulum instantiation
    ├── doublePendulum.cpp      # Physics update, rendering, shape management
    └── include/
        └── doublePendulum.hpp  # DoublePendulum class declaration
```

## Requirements

- **CMake** ≥ 3.28
- A **C++17**-capable compiler (GCC, Clang, or MSVC)
- Internet access during the first build (CMake fetches SFML 3.1.0 via `FetchContent`)

## Building

```bash
cmake -B build
cmake --build build
./build/bin/main
```

On Windows with Visual Studio the project is set as the startup project automatically.

## Controls

| Key | Action |
|-----|--------|
| **Space** | Randomise starting angles and restart the simulation |
| Close window | Quit |

## Configuration

A few constants at the top of `doublePendulum.cpp` and `main.cpp` can be tweaked without touching any physics logic:

| Constant | Location | Default | Description |
|----------|----------|---------|-------------|
| `WIDTH` / `HEIGHT` | `main.cpp` | 900 × 600 | Window size in pixels |
| `L1` / `L2` | `main.cpp` | 150 / 200 | Arm lengths in pixels |
| `G` | `doublePendulum.cpp` | 1000 | Gravitational constant (pixels/s²) |
| `LINE_WEIGHT` | `doublePendulum.cpp` | 5 | Arm thickness in pixels |
| `WEIGHT_RADIUS` | `doublePendulum.cpp` | 10 | Bob radius in pixels |
| `m1` / `m2` | `doublePendulum.hpp` | 5 / 5 | Bob masses |

## License

See [LICENSE.md](LICENSE.md).
