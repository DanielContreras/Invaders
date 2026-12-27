#ifndef TYPES_H_
#define TYPES_H_

#include <bitset>
#include <cstdint>

/// The game and its entity component system (ECS).
///
/// The ECS in core/ is based on Austin Morlan's
/// [A Simple Entity Component System](https://austinmorlan.com/posts/entity_component_system/).
namespace invaders {

/// A thing in the game, like the ship or a bullet. It's only a number: its data is in components.
using Entity = std::uint32_t;
/// How many entities can exist at the same time.
constexpr Entity max_entities = 100;
/// The number of a component type, which is also its bit in a Signature.
using ComponentType = std::uint8_t;
/// How many component types can be registered.
constexpr ComponentType max_components = 32;
/// Which component types an entity has, or a system needs: one bit per type.
using Signature = std::bitset<max_components>;

} // namespace invaders

#endif // TYPES_H_
