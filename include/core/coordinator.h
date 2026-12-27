#ifndef COORDINATOR_H_
#define COORDINATOR_H_

#include "core/component_manager.h"
#include "core/entity_manager.h"
#include "core/system_manager.h"
#include "core/types.h"
#include "log.h"

namespace invaders {

/// The one interface the game uses: keeps entities, components, and systems in sync.
///
/// Register the components first, then the systems, and then create entities:
///
/// @code
/// Coordinator coordinator;
/// coordinator.register_component<Transform>();
/// coordinator.register_component<RigidBody>();
/// auto& movement = coordinator.register_system<MovementSystem>(
///   coordinator.make_signature<Transform, RigidBody>());
///
/// const Entity ship = coordinator.create_entity();
/// coordinator.add_component(ship, Transform{});
/// coordinator.add_component(ship, RigidBody{}); // Now movement works on the ship
/// @endcode
class Coordinator {
public:
  Coordinator() { LOG_DEBUG("Coordinator successfully initialized"); }

  /// Creates an entity with no components.
  ///
  /// @pre There are fewer than max_entities entities.
  /// @return Its number, which may have belonged to an entity that was destroyed.
  Entity create_entity() {
    LOG_TRACE("Entity created");
    return entity_manager_.create_entity();
  }

  /// Destroys an entity and its components, and removes it from every system.
  void destroy_entity(Entity entity) {
    LOG_TRACE("Entity destroyed");
    entity_manager_.destroy_entity(entity);
    component_manager_.entity_destroyed(entity);
    system_manager_.entity_destroyed(entity);
  }

  /// Makes a component type ready to use.
  ///
  /// @tparam T The type of component. Each one is registered once, before it's used.
  template <typename T>
  void register_component() {
    component_manager_.register_component<T>();
    LOG_DEBUG("Component Registered");
  }

  /// Adds a component to an entity, and the entity to the systems it now matches.
  ///
  /// @pre The entity doesn't have a component of this type yet.
  template <typename T>
  void add_component(Entity entity, T component) {
    component_manager_.add_component<T>(entity, component);

    auto signature = entity_manager_.get_signature(entity);
    signature.set(component_manager_.get_component_type<T>(), true);
    entity_manager_.set_signature(entity, signature);

    system_manager_.entity_signature_changed(entity, signature);
    LOG_TRACE("Component added");
  }

  /// Removes a component from an entity, and the entity from the systems that need it.
  ///
  /// @pre The entity has a component of this type.
  template <typename T>
  void remove_component(Entity entity) {
    component_manager_.remove_component<T>(entity);

    auto signature = entity_manager_.get_signature(entity);
    signature.set(component_manager_.get_component_type<T>(), false);
    entity_manager_.set_signature(entity, signature);

    system_manager_.entity_signature_changed(entity, signature);
    LOG_TRACE("Component removed");
  }

  /// Finds an entity's component.
  ///
  /// @pre The entity has a component of this type.
  /// @return A reference that is only safe to use until a component of this type is removed.
  template <typename T>
  T& get_component(Entity entity) {
    return component_manager_.get_component<T>(entity);
  }

  /// Whether an entity has a component of a type.
  ///
  /// False for a destroyed entity too, as long as its number hasn't been handed out again.
  template <typename T>
  bool has_component(Entity entity) const {
    return entity_manager_.get_signature(entity).test(get_component_type<T>());
  }

  /// Finds the number of a component type, which is its bit in a Signature.
  template <typename T>
  ComponentType get_component_type() const {
    return component_manager_.get_component_type<T>();
  }

  /// Creates a system. The Coordinator owns it.
  ///
  /// @tparam T The system's class. Each one is registered once.
  /// @param signature The components an entity needs, usually from make_signature().
  /// @return The new system, which stays valid as long as the Coordinator does.
  template <typename T>
  T& register_system(Signature signature) {
    LOG_DEBUG("System registered");
    return system_manager_.register_system<T>(signature);
  }

  /// Builds a signature from component types, like `make_signature<Transform, Renderable>()`.
  ///
  /// @tparam Components The types, which must be registered already.
  template <typename... Components>
  Signature make_signature() const {
    Signature signature;
    (signature.set(get_component_type<Components>()), ...);
    return signature;
  }

private:
  ComponentManager component_manager_;
  EntityManager entity_manager_;
  SystemManager system_manager_;
};

} // namespace invaders

#endif // COORDINATOR_H_
