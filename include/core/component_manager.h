#ifndef COMPONENT_MANAGER_H_
#define COMPONENT_MANAGER_H_

#include <cassert>
#include <memory>
#include <typeindex>
#include <unordered_map>

#include "core/component_array.h"
#include "core/types.h"

namespace invaders {

/// Keeps one ComponentArray for each type of component.
class ComponentManager {
public:
  /// Gives a component type its number, and an array to store its components.
  ///
  /// @tparam T The type of component. Each one is registered once, before it's used.
  template <typename T>
  void register_component() {
    const std::type_index type = typeid(T);

    assert(component_types_.find(type) == component_types_.end() &&
           "Registering component type more than once.");
    assert(next_component_type_ < max_components && "Too many component types.");
    // Add this component type to the component type map
    component_types_.insert({type, next_component_type_});
    // Create a ComponentArray pointer and add it to the component arrays map
    component_arrays_.insert({type, std::make_unique<ComponentArray<T>>()});
    // Increment the value so that the next component registered will be different
    ++next_component_type_;
  }

  /// Finds the number of a component type, which is its bit in a Signature.
  template <typename T>
  ComponentType get_component_type() const {
    const auto it = component_types_.find(typeid(T));
    assert(it != component_types_.end() && "Component not registered before use.");
    return it->second;
  }

  /// Adds a component to an entity that doesn't have one of this type yet.
  template <typename T>
  void add_component(Entity entity, T component) {
    get_component_array<T>().insert_data(entity, component);
  }

  /// Removes a component from an entity that has one of this type.
  template <typename T>
  void remove_component(Entity entity) {
    get_component_array<T>().remove_data(entity);
  }

  /// Finds an entity's component.
  ///
  /// @pre The entity has a component of this type.
  /// @return A reference that is only safe to use until a component of this type is removed.
  template <typename T>
  T& get_component(Entity entity) {
    return get_component_array<T>().get_data(entity);
  }

  /// Removes every component the entity has.
  void entity_destroyed(Entity entity) {
    for (auto const& [type, array] : component_arrays_) {
      array->entity_destroyed(entity);
    }
  }

private:
  std::unordered_map<std::type_index, ComponentType> component_types_{};
  std::unordered_map<std::type_index, std::unique_ptr<IComponentArray>> component_arrays_{};
  ComponentType next_component_type_ = 0;

  template <typename T>
  ComponentArray<T>& get_component_array() {
    const auto it = component_arrays_.find(typeid(T));
    assert(it != component_arrays_.end() && "Component not registered before use.");
    return static_cast<ComponentArray<T>&>(*it->second);
  }
};

} // namespace invaders

#endif // COMPONENT_MANAGER_H_
