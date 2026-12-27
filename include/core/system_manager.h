#ifndef SYSTEM_MANAGER_H_
#define SYSTEM_MANAGER_H_

#include <cassert>
#include <memory>
#include <typeindex>
#include <unordered_map>

#include "core/system.h"
#include "core/types.h"

namespace invaders {

/// Owns the systems, and keeps each one's list of entities up to date.
class SystemManager {
public:
  /// Creates a system.
  ///
  /// It's registered together with its signature, so it can never be matched against entities while
  /// its signature is still empty.
  ///
  /// @tparam T The system's class. Each one is registered once.
  /// @param signature The components an entity needs for the system to work on it.
  /// @return The new system, which stays valid as long as this manager does.
  template <typename T>
  T& register_system(Signature signature) {
    const std::type_index type = typeid(T);

    assert(systems_.find(type) == systems_.end() && "Registering system more than once.");

    auto system = std::make_unique<T>();
    T& ref = *system;
    systems_.insert({type, Entry{std::move(system), signature}});
    return ref;
  }

  /// Removes the entity from every system.
  void entity_destroyed(Entity entity) {
    // entities_ is a set, so erasing a missing entity is fine
    for (auto& [type, entry] : systems_) {
      entry.system->entities_.erase(entity);
    }
  }

  /// Adds the entity to the systems it now matches, and removes it from the others.
  ///
  /// @param entity The entity that gained or lost a component.
  /// @param entity_signature All the components it has now.
  void entity_signature_changed(Entity entity, Signature entity_signature) {
    for (auto& [type, entry] : systems_) {
      // The entity has at least every component the system needs
      if ((entity_signature & entry.signature) == entry.signature) {
        entry.system->entities_.insert(entity);
      } else {
        entry.system->entities_.erase(entity);
      }
    }
  }

private:
  struct Entry {
    std::unique_ptr<System> system;
    Signature signature;
  };

  std::unordered_map<std::type_index, Entry> systems_;
};

} // namespace invaders

#endif // SYSTEM_MANAGER_H_
