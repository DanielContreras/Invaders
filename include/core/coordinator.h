#ifndef COORDINATOR_H_
#define COORDINATOR_H_

#include "core/component_manager.h"
#include "core/entity_manager.h"
#include "core/system_manager.h"
#include "core/types.h"
#include "log.h"

namespace invaders {

// The one interface the game uses: keeps entities, components, and systems in sync
class Coordinator {
public:
  Coordinator() { LOG_DEBUG("Coordinator successfully initialized"); }
  Entity create_entity() {
    LOG_TRACE("Entity created");
    return entity_manager_.create_entity();
  }

  void destroy_entity(Entity entity) {
    LOG_TRACE("Entity destroyed");
    entity_manager_.destroy_entity(entity);
    component_manager_.entity_destroyed(entity);
    system_manager_.entity_destroyed(entity);
  }

  template <typename T>
  void register_component() {
    component_manager_.register_component<T>();
    LOG_DEBUG("Component Registered");
  }

  template <typename T>
  void add_component(Entity entity, T component) {
    component_manager_.add_component<T>(entity, component);

    auto signature = entity_manager_.get_signature(entity);
    signature.set(component_manager_.get_component_type<T>(), true);
    entity_manager_.set_signature(entity, signature);

    system_manager_.entity_signature_changed(entity, signature);
    LOG_TRACE("Component added");
  }

  template <typename T>
  void remove_component(Entity entity) {
    component_manager_.remove_component<T>(entity);

    auto signature = entity_manager_.get_signature(entity);
    signature.set(component_manager_.get_component_type<T>(), false);
    entity_manager_.set_signature(entity, signature);

    system_manager_.entity_signature_changed(entity, signature);
    LOG_TRACE("Component removed");
  }

  template <typename T>
  T& get_component(Entity entity) {
    return component_manager_.get_component<T>(entity);
  }

  // False for a destroyed entity too, as long as its id hasn't been handed out again
  template <typename T>
  bool has_component(Entity entity) const {
    return entity_manager_.get_signature(entity).test(get_component_type<T>());
  }

  template <typename T>
  ComponentType get_component_type() const {
    return component_manager_.get_component_type<T>();
  }

  // The Coordinator owns the system; the returned reference stays valid as long as it does
  template <typename T>
  T& register_system(Signature signature) {
    LOG_DEBUG("System registered");
    return system_manager_.register_system<T>(signature);
  }

  // Builds a signature from component types: make_signature<Transform, Renderable>()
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
