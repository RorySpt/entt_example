// EnTT C++20 particle system example with modern syntax
#include <entt/entt.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <ranges>
#include <concepts>
#include <format>
#include <cstdlib>
#include <ctime>

// Define particle components
struct Position {
    float x, y;
};

struct Velocity {
    float dx, dy;
};

struct Lifetime {
    float total;  // Total lifetime in seconds
    float current; // Current age in seconds
};

struct Color {
    float r, g, b, a; // RGBA color values (0.0-1.0)
};

// Tag to identify particle entities
struct Particle {};

// A concept for numeric components
template<typename T>
concept Numeric = std::is_arithmetic_v<T>;

// A system that updates particles (position, velocity, lifetime)
void update_particle_system(entt::registry& registry, float delta_time) {
    // Get all particles with Position, Velocity, and Lifetime
    auto view = registry.view<Position, Velocity, Lifetime>();

    // Modern C++20 range-based for loop with structured bindings
    for (auto [entity, pos, vel, lifetime] : view.each()) {
        // Update position based on velocity
        pos.x += vel.dx * delta_time;
        pos.y += vel.dy * delta_time;

        // Update age
        lifetime.current += delta_time;

        // Apply simple gravity (optional)
        vel.dy -= 9.8f * delta_time;

        // Using std::format (C++20) for formatted output
        std::cout << std::format("Particle {}: age {:.1f}/{:.1f}s, pos ({:.1f}, {:.1f})\n",
                                 static_cast<uint32_t>(entity), lifetime.current,
                                 lifetime.total, pos.x, pos.y);
    }
}

// A system that spawns new particles
void spawn_particle_system(entt::registry& registry, float current_time) {
    // Spawn a new particle every 0.5 seconds
    static float last_spawn_time = 0.0f;

    if (current_time - last_spawn_time > 0.5f) {
        auto particle = registry.create();

        // Random position around origin
        float x = static_cast<float>(rand() % 100 - 50) / 10.0f;
        float y = static_cast<float>(rand() % 100 - 50) / 10.0f;

        // Random velocity
        float dx = static_cast<float>(rand() % 100 - 50) / 20.0f;
        float dy = static_cast<float>(rand() % 100) / 20.0f;

        // Random lifetime (2-5 seconds)
        float lifetime = 2.0f + static_cast<float>(rand() % 30) / 10.0f;

        // Random color
        float r = static_cast<float>(rand() % 100) / 100.0f;
        float g = static_cast<float>(rand() % 100) / 100.0f;
        float b = static_cast<float>(rand() % 100) / 100.0f;

        // Add components
        registry.emplace<Position>(particle, x, y);
        registry.emplace<Velocity>(particle, dx, dy);
        registry.emplace<Lifetime>(particle, lifetime, 0.0f);
        registry.emplace<Color>(particle, r, g, b, 1.0f);
        registry.emplace<Particle>(particle);

        std::cout << std::format("Spawned particle {} at ({:.1f}, {:.1f}), lifetime {:.1f}s\n",
                                 static_cast<uint32_t>(particle), x, y, lifetime);

        last_spawn_time = current_time;
    }
}

// A system that destroys old particles
void destroy_old_particles_system(entt::registry& registry) {
    // Get all particles with Lifetime component
    auto view = registry.view<Lifetime>();

    // Collect entities to destroy
    std::vector<entt::entity> to_destroy;

    for (auto [entity, lifetime] : view.each()) {
        if (lifetime.current >= lifetime.total) {
            to_destroy.push_back(entity);
        }
    }

    // Destroy old particles
    for (auto entity : to_destroy) {
        std::cout << std::format("Destroying particle {} (age {:.1f}/{:.1f}s)\n",
                                 static_cast<uint32_t>(entity),
                                 registry.get<Lifetime>(entity).current,
                                 registry.get<Lifetime>(entity).total);
        registry.destroy(entity);
    }
}

// A templated system for numeric components
template<Numeric T>
void report_numeric_system(const entt::registry& registry) {
    // This would iterate over components of numeric type T
    // For demonstration, we just print a message
    std::cout << std::format("Numeric system for type {} (size: {})\n",
                             typeid(T).name(), sizeof(T));
}

// Example using groups for more efficient iteration of particles
void particle_group_example(entt::registry& registry) {
    // Create a group for particles with Position, Velocity, and optionally Color
    auto group = registry.group<Position, Velocity>(entt::get<Color>);

    std::cout << "Particles with color (group iteration):\n";
    for (auto entity : group) {
        auto& pos = group.get<Position>(entity);
        auto& vel = group.get<Velocity>(entity);
        auto& color = registry.get<Color>(entity);

        std::cout << std::format("  Particle {}: pos ({:.1f}, {:.1f}), color ({:.1f}, {:.1f}, {:.1f})\n",
                                 static_cast<uint32_t>(entity), pos.x, pos.y,
                                 color.r, color.g, color.b);
    }
}

int main() {
    // Seed random number generator
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Create the ECS registry
    entt::registry registry;

    // Track simulation time
    float simulation_time = 0.0f;
    const float delta_time = 0.1f; // 10 FPS simulation
    const float total_simulation_time = 10.0f; // Simulate for 10 seconds

    std::cout << "=== Particle System Simulation ===\n";
    std::cout << "Simulation parameters:\n";
    std::cout << std::format("  Delta time: {:.1f}s\n", delta_time);
    std::cout << std::format("  Total time: {:.1f}s\n", total_simulation_time);
    std::cout << "  Particles will spawn every 0.5 seconds\n";
    std::cout << "  Particles have lifetime 2-5 seconds\n";
    std::cout << "  Gravity is applied (9.8 m/s²)\n\n";

    // Create a few initial particles
    std::cout << "Creating initial particles...\n";
    for (int i = 0; i < 3; ++i) {
        auto particle = registry.create();

        // Position at origin
        float x = static_cast<float>(i * 2 - 2);
        float y = 0.0f;

        // Initial velocity
        float dx = static_cast<float>(i - 1) * 2.0f;
        float dy = 5.0f + static_cast<float>(i) * 2.0f;

        // Lifetime
        float lifetime = 3.0f + static_cast<float>(i);

        // Color based on index
        float r = static_cast<float>(i) * 0.5f;
        float g = 1.0f - static_cast<float>(i) * 0.3f;
        float b = 0.5f;

        // Add components
        registry.emplace<Position>(particle, x, y);
        registry.emplace<Velocity>(particle, dx, dy);
        registry.emplace<Lifetime>(particle, lifetime, 0.0f);
        registry.emplace<Color>(particle, r, g, b, 1.0f);
        registry.emplace<Particle>(particle);

        std::cout << std::format("  Particle {} at ({:.1f}, {:.1f}), velocity ({:.1f}, {:.1f})\n",
                                 static_cast<uint32_t>(particle), x, y, dx, dy);
    }

    // Main simulation loop
    std::cout << "\n=== Starting simulation ===\n";
    while (simulation_time < total_simulation_time) {
        std::cout << std::format("\nTime: {:.1f}s\n", simulation_time);

        // Run systems in order
        spawn_particle_system(registry, simulation_time);
        update_particle_system(registry, delta_time);
        destroy_old_particles_system(registry);

        // Optional: show particle count
        auto particle_count = registry.view<Particle>().size();
        std::cout << std::format("Active particles: {}\n", particle_count);

        // Optional: demonstrate group iteration every 2 seconds
        if (static_cast<int>(simulation_time) % 2 == 0 && particle_count > 0) {
            particle_group_example(registry);
        }

        // Advance simulation time
        simulation_time += delta_time;
    }

    // Final statistics
    std::cout << "\n=== Simulation Complete ===\n";
    auto remaining_particles = registry.view<Particle>().size();
    std::cout << std::format("Remaining particles: {}\n", remaining_particles);

    // Demonstrate component access with modern patterns
    if (remaining_particles > 0) {
        std::cout << "\n=== Final particle states ===\n";
        auto view = registry.view<const Position, const Lifetime, const Color>();

        for (auto [entity, pos, lifetime, color] : view.each()) {
            std::cout << std::format("Particle {}: pos ({:.1f}, {:.1f}), age {:.1f}/{:.1f}s\n",
                                     static_cast<uint32_t>(entity), pos.x, pos.y,
                                     lifetime.current, lifetime.total);
        }
    }

    // Clean up any remaining particles
    registry.clear();
    std::cout << "\nCleaned up registry.\n";

    return 0;
}