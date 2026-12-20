#ifndef TYPES_H_
#define TYPES_H_

#include <bitset>
#include <cstdint>

// The ECS in core/ is based on Austin Morlan's "A Simple Entity Component System" (2019):
// https://austinmorlan.com/posts/entity_component_system/

using Entity = std::uint32_t;
const Entity max_entities = 100;
using ComponentType = std::uint8_t;
const ComponentType max_components = 32;
using Signature = std::bitset<max_components>;

#endif // TYPES_H_
