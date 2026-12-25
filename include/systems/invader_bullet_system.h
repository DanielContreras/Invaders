#ifndef INVADER_BULLET_SYSTEM_H_
#define INVADER_BULLET_SYSTEM_H_

#include "core/system.h"

namespace invaders {

class Coordinator;

// Keeps track of the invaders' bullets: entities with an InvaderBullet
class InvaderBulletSystem : public System {
public:
  void destroy_all(Coordinator& coordinator) const;
};

} // namespace invaders

#endif // INVADER_BULLET_SYSTEM_H_
