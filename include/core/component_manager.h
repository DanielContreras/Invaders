#ifndef COMPONENT_MANAGER_H_
#define COMPONENT_MANAGER_H_

#include <cassert>
#include <memory>
#include <typeindex>
#include <unordered_map>

#include "core/component_array.h"
#include "core/types.h"

namespace invaders {

class ComponentManager {
public:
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

  template <typename T>
  ComponentType get_component_type() const {
    const auto it = component_types_.find(typeid(T));
    assert(it != component_types_.end() && "Component not registered before use.");
    // This component's bit in a signature
    return it->second;
  }

  template <typename T>
  void add_component(Entity entity, T component) {
    // Add a component to the array for an entity
    get_component_array<T>().insert_data(entity, component);
  }

  template <typename T>
  void remove_component(Entity entity) {
    // Remove a component from the array for an entity
    get_component_array<T>().remove_data(entity);
  }

  template <typename T>
  T& get_component(Entity entity) {
    // Get a reference to a component from the array for an entity
    return get_component_array<T>().get_data(entity);
  }

  void entity_destroyed(Entity entity) {
    // Notify each component array that an entity has been destroyed
    // If it has a component for that entity, it will remove it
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
