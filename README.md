# Particle Gravity Simulator

A real-time particle physics simulation built with C++ and OpenGL. The goal is to simulate gravitational interaction between particles using Newton's law of universal gravitation.

> ⚠️ **Work in Progress** — Core rendering is functional, but physics simulation is not yet implemented.

---

## Features

- OpenGL rendering via GLAD and GLFW
- Circle primitive rendering using `GL_TRIANGLE_FAN`
- Per-vertex color support via GLSL shaders
- Delta time tracking for frame-independent physics (in progress)
- Particle struct with mass, radius, position, velocity, and color

---

## Dependencies

- [GLFW](https://www.glfw.org/) — window and input management
- [GLAD](https://glad.dav1d.de/) — OpenGL function loader
- [GLM](https://github.com/g-truc/glm) — math library (vectors, matrices)
- OpenGL 4.2+

---

## Building

```bash
# Example using g++ (adjust include/lib paths as needed)
g++ src/main.cpp -o sim -lGL -lglfw -ldl
```

Or with CMake if a `CMakeLists.txt` is present:

```bash
mkdir build && cd build
cmake ..
make
```

---

## Project Structure

```
.
├── src/
│   ├── main.cpp          # Entry point, particle setup, render loop
│   ├── primitives.h      # CIRCLE primitive (geometry + draw)
│   ├── mesh.h            # VAO/VBO management (MESH struct)
│   ├── shader.h          # GLSL shader loading and compilation
│   └── shaders/
│       ├── vertex.glsl   # Passes position and color to fragment stage
│       └── fragment.glsl # Outputs per-vertex color
```

---

## How It Works

### Rendering

Each particle owns a `CIRCLE`, which generates a vertex fan of 64 sides around a center point. Vertices are interleaved as `[position, color, position, color, ...]` and uploaded to the GPU as a single VBO. The shader reads these at attribute locations 0 and 1.

Coordinates are normalized before upload — positions are divided by 100 and colors by 255 — so they fit in OpenGL's clip space and `[0,1]` color range respectively.

### Physics (Planned)

The gravitational constant `G = 6.672 × 10⁻¹¹` is already defined. The intended simulation loop will:

1. Compute pairwise gravitational force: `F = G * m1 * m2 / r²`
2. Derive acceleration: `a = F / m`
3. Integrate velocity and position using delta time each frame

The `updatePosition` method on `PARTICLE` is stubbed and awaiting implementation.

---

## Roadmap

- [ ] Implement gravitational force calculations between particles
- [ ] Integrate velocity/position updates using delta time
- [ ] Handle particle collisions
- [ ] Support dynamic particle spawning (mouse click?)
- [ ] Add trails or visual effects
- [ ] Support configurable particle count and initial conditions

---

## Constants

| Symbol | Value | Description |
|--------|-------|-------------|
| `G` | `6.672 × 10⁻¹¹` | Gravitational constant (N·m²/kg²) |
| `W_WIDTH` | `800` | Window width (px) |
| `W_HEIGHT` | `800` | Window height (px) |
