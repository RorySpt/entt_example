# EnTT Particle System Example

A C++20 particle system example using the EnTT entity-component-system (ECS) library with modern syntax.

## Features

- Pure particle simulation without rendering dependencies
- Modern C++20 features: `std::format`, concepts, ranges, structured bindings
- Complete particle lifecycle: spawn, update, destroy
- Gravity simulation and random particle properties
- Efficient ECS patterns using EnTT views and groups

## Prerequisites

- CMake 3.20+
- C++20 compatible compiler (GCC 11+, Clang 12+, MSVC 2019+)
- Git (for submodule management)

## Building

### First-time setup (clone with submodules)

```bash
# Clone repository with submodules
git clone --recursive https://github.com/your-username/entt-particle-example.git
cd entt-particle-example
```

Or if already cloned:

```bash
git clone https://github.com/your-username/entt-particle-example.git
cd entt-particle-example
git submodule update --init --recursive
```

### Build and run

```bash
# Using the convenience script
./build_and_run.sh

# Or manually
mkdir build && cd build
cmake .. -DUSE_SYSTEM_ENTT=OFF
cmake --build .
./entt_example
```

## Project Structure

- `entt_example.cpp` - Main particle system implementation
- `CMakeLists.txt` - Build configuration with submodule support
- `external/entt/` - EnTT library (submodule)
- `build_and_run.sh` - Build automation script

## EnTT Integration Options

The CMake configuration supports three ways to use EnTT:

1. **Submodule (default)**: Uses the EnTT submodule in `external/entt/`
2. **System installation**: Set `-DUSE_SYSTEM_ENTT=ON` to use system-installed EnTT
3. **Automatic fetch**: If submodule is missing, FetchContent downloads EnTT automatically

## Example Output

```
=== Particle System Simulation ===
Creating initial particles...
  Particle 0 at (-2.0, 0.0), velocity (-2.0, 5.0)
  Particle 1 at (0.0, 0.0), velocity (0.0, 7.0)

Time: 0.0s
Particle 0: age 0.1/3.0s, pos (-2.2, 0.5)
Active particles: 2

Time: 0.5s
Spawned particle 2 at (3.2, -1.5), lifetime 3.7s
...
```

## Code Highlights

- **Particle components**: Position, Velocity, Lifetime, Color
- **Systems**: Spawning, updating with gravity, lifetime-based destruction
- **Modern C++**: `std::format`, structured bindings, concepts, ranges
- **ECS patterns**: Views, groups, efficient iteration

## Extending

- Add new particle components (Size, Rotation, Texture)
- Implement particle emitters with different spawn patterns
- Add collision detection between particles
- Create particle pooling for performance
- Integrate with a rendering backend

## License

MIT License - see LICENSE file for details.