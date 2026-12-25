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

// What destroying one adds to the score
constexpr int points(InvaderType type) {
  switch (type) {
  case InvaderType::squid:
    return 30;
  case InvaderType::crab:
    return 20;
  case InvaderType::octopus:
    return 10;
  }
  return 0;
}

} // namespace invaders

#endif // INVADER_H_
