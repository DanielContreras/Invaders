#ifndef INVADER_H_
#define INVADER_H_

namespace invaders {

enum class InvaderType {
  squid,
  crab,
  octopus
};

// Marks an invader, and says which kind it is
struct Invader {
  InvaderType type = InvaderType::octopus;
};

} // namespace invaders

#endif // INVADER_H_
