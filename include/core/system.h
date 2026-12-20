#ifndef SYSTEM_H_
#define SYSTEM_H_

#include <set>

#include "core/types.h"

namespace invaders {

class System {
public:
  // Systems are deleted through a System pointer, so the destructor must be virtual
  virtual ~System() = default;

  // Every entity whose signature matches this system's, kept up to date by SystemManager
  std::set<Entity> entities_;
};

} // namespace invaders

#endif // SYSTEM_H_
