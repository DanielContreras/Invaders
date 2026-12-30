# Architecture

This page explains how the game is put together, and how to add something to it. For what a class or function does, see its comment in the header, or the API reference described in the [README](../README.md).

## The folders

`include/` and `src/` have the same folders: declarations in one, definitions in the other. Small things live only in a header.

| Folder | What's in it |
|---|---|
| `core/` | The entity component system, and measuring frame times. It knows nothing about the game's rules |
| `components/` | The data an entity can have |
| `systems/` | The code that works on that data |
| `game/` | The game itself: what exists, what happens each frame, and the rules |
| `math/` | Vectors and rectangles |
| `sdlwrap/` | C++ classes around SDL, which free what they load |

## Entities, components and systems

Everything on screen is built from three things:

- An **entity** is a thing in the game, like the ship or a bullet. It's only a number.
- A **component** is a small struct with data about an entity, like `Transform` (where it is) or `RigidBody` (how fast it moves). It has no behavior.
- A **system** is the behavior. It works on every entity that has the components it needs.

An entity is what its components make it. There's no `Ship` class and no `Bullet` class, only these combinations:

| Entity | Components |
|---|---|
| Ship | `Transform`, `Renderable`, `RigidBody`, `Collider`, `Player`, `Bounds` |
| Invader | `Transform`, `Renderable`, `Collider`, `Animation`, `Invader` |
| Player's bullet | `Transform`, `Renderable`, `RigidBody`, `Collider`, `PlayerBullet`, `DestroyOffScreen` |
| Invader's bullet | `Transform`, `Renderable`, `RigidBody`, `Collider`, `Animation`, `FrameTimer`, `InvaderBullet`, `DestroyOffScreen` |
| Bonus ship | `Transform`, `Renderable`, `RigidBody`, `Collider`, `Animation`, `FrameTimer`, `BonusShip`, `DestroyOffScreen` |
| Shield | `Transform`, `Renderable`, `Collider`, `Shield` |
| Explosions, and the bonus ship's points | `Transform`, `Renderable`, `Lifetime` |
| Text and spare ships | `Transform`, `Renderable` |

That makes behavior easy to reuse. `MovementSystem` moves everything with a `Transform` and a `RigidBody`, so it moves the ship and both kinds of bullets without knowing what they are. Invaders have no `RigidBody`, so it leaves them alone, and `FleetSystem` moves them instead.

Some components are empty, like `PlayerBullet`. They only mark an entity, so that other code can recognize it.

### How a system finds its entities

The `Coordinator` ties everything together, and the game only talks to that class:

1. Each system is registered with a **signature**: the list of components it needs.
2. When an entity gains or loses a component, the `Coordinator` compares it with every signature. It adds the entity to the systems that now match, and removes it from the others.
3. So each system always has an up-to-date list, `entities_`, and only has to loop over it.

**Never create or destroy an entity while looping over `entities_`**, because that changes the list. Collect the entities first and destroy them after the loop, like `LifetimeSystem` does.

## What happens each frame

`main()` runs the loop. For every frame, it calls three functions of `Game`, and then sleeps until the next frame is due:

1. `handle_events()` reads the keyboard, and notices when the window is closed.
2. `update(dt)` moves the game forward by `dt` seconds.
3. `render()` draws every entity.

The game always draws a picture of `utils::width` x `utils::height` pixels. `main()` starts with a window that fits on the screen, and SDL scales the picture to the window. So the rest of the code never needs to know how large the window really is.

Speeds are per second and get multiplied by `dt`, so the game runs equally fast at any frame rate.

Hits are only noticed where things end up. In a slow frame, a bullet could move so far that it skips an invader, so `main()` splits a frame that took longer than `utils::max_step` into several shorter calls to `update()`. A normal frame is a single call.

### The order in update()

`Game::update()` does these steps in this order. Where the order matters, the last column says why:

| Step | What it does | Why it's here |
|---|---|---|
| 1. `PlayerSystem` | Turns the keys into the ship's velocity | Before the movement, so a key works in the same frame |
| 2. `MovementSystem` | Moves everything that has a velocity | |
| 3. `FleetSystem` | Marches the invaders | |
| 4. `BoundsSystem` | Pulls the ship back onto the screen | After the movement, because it corrects the new position |
| 5. `OffScreenSystem` | Destroys bullets and bonus ships that left the screen | After the movement, for the same reason |
| 6. `LifetimeSystem` | Destroys explosions and points whose time is up | |
| 7. `AnimationSystem` | Shows the next frame of the invaders' bullets and the bonus ship | |
| 8. The bonus ship | Sends one when it's time, and shows what a hit one was worth | |
| 9. Collisions | Finds what overlaps, and decides what that means | After everything has moved, so it sees where things end up |
| 10. Landing | Ends the game if the invaders reached the ship | After the hits, so an invader that was just destroyed can't land |
| 11. The next wave | Starts it shortly after the last invader is hit | After the hits, because they decide whether any invaders are left |
| 12. Sounds | Plays the march, and the bonus ship's hum. Other sounds play right where something happens | After the hits and the next wave, so it knows what's still there |
| 13. `InvaderFireSystem` | Picks an invader to shoot | After the hits, so an invader that was just destroyed can't shoot |
| 14. The player's shot | Fires if Space is held and no earlier shot is in the way | Last, so the bullet starts where the ship ended up |

There are two exceptions. While the ship explodes, only the explosion runs, and everything else waits, like in the original game. After game over, `update()` does nothing.

### Where the rules are

Systems do one general thing each, and don't know the rules. `CollisionSystem` only reports which entities overlap. `Game` decides that a player's bullet destroys an invader, and what that's worth. When you add a rule, it usually belongs in `Game`.

## Adding a component

As an example, let's make entities grow. First, the data goes in a new file, `include/components/grow.h`:

```cpp
#ifndef GROW_H_
#define GROW_H_

namespace invaders {

/// Makes an entity bigger over time.
struct Grow {
  float speed = 0.0f; ///< How much its scale grows per second.
};

} // namespace invaders

#endif // GROW_H_
```

Then register it at the top of `Game::init()`, next to the others:

```cpp
coordinator_.register_component<Grow>();
```

If you forget this, a debug build stops with a message as soon as something uses the component.

## Adding a system

1. Declare it in `include/systems/grow_system.h`:

   ```cpp
   #ifndef GROW_SYSTEM_H_
   #define GROW_SYSTEM_H_

   #include "core/system.h"

   namespace invaders {

   class Coordinator;

   /// Makes every entity with a Grow and a Transform bigger.
   class GrowSystem : public System {
   public:
     /// Grows every entity a little.
     ///
     /// @param coordinator Holds the entities' components.
     /// @param dt The time since the last update, in seconds.
     void update(Coordinator& coordinator, float dt) const;
   };

   } // namespace invaders

   #endif // GROW_SYSTEM_H_
   ```

2. Define it in `src/systems/grow_system.cc`. CMake finds new files in `src/` by itself:

   ```cpp
   #include "systems/grow_system.h"

   #include "components/grow.h"
   #include "components/transform.h"
   #include "core/coordinator.h"

   namespace invaders {

   void GrowSystem::update(Coordinator& coordinator, float dt) const {
     for (const Entity entity : entities_) {
       const float growth = coordinator.get_component<Grow>(entity).speed * dt;
       coordinator.get_component<Transform>(entity).scale += {growth, growth};
     }
   }

   } // namespace invaders
   ```

3. Add a pointer to it in `include/game/game.h`:

   ```cpp
   GrowSystem* grow_system_ = nullptr;
   ```

4. Register it in `Game::init()`, **after all the components and before any entity is created**. An entity only joins the systems that exist when it gets its components:

   ```cpp
   grow_system_ =
     &coordinator_.register_system<GrowSystem>(coordinator_.make_signature<Grow, Transform>());
   ```

5. Call it in `Game::update()`. Think about what it needs to run after, and what relies on it:

   ```cpp
   grow_system_->update(coordinator_, dt);
   ```

6. Give an entity the component, and the system picks it up:

   ```cpp
   coordinator_.add_component(explosion, Grow{.speed = 2.0f});
   ```

7. Test it in `tests/grow_system_test.cc`. Add both the test and `grow_system.cc` to `tests/CMakeLists.txt`, which lists its files one by one. `tests/lifetime_system_test.cc` is a good example to start from.
