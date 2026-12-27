#ifndef BOUNDS_SYSTEM_H_
#define BOUNDS_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

/// Keeps every entity that has a Transform and a Bounds inside its bounds.
class BoundsSystem : public System {
public:
  /// Moves every entity that has gone too far back to the nearest place it can be.
  ///
  /// It corrects positions after they change, so run this one after MovementSystem.
  void update(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // BOUNDS_SYSTEM_H_
