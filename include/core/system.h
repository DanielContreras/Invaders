#ifndef SYSTEM_H_
#define SYSTEM_H_

#include <set>

#include "core/types.h"

namespace invaders {

/// The base class of every system: code that works on all the entities with certain components.
class System {
public:
  // Systems are deleted through a System pointer, so the destructor must be virtual
  virtual ~System() = default;

  /// Every entity whose signature matches this system's. SystemManager keeps it up to date.
  ///
  /// Creating or destroying entities can change it, so don't do that while looping over it.
  std::set<Entity> entities_;
};

} // namespace invaders

#endif // SYSTEM_H_
