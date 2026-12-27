#ifndef INVADER_H_
#define INVADER_H_

namespace invaders {

/// The kinds of invaders, from the top of the formation to the bottom.
enum class InvaderType {
  squid,
  crab,
  octopus
};

/// Marks an invader, and says which kind it is.
struct Invader {
  InvaderType type = InvaderType::octopus; ///< Decides its sprite, its hitbox and its points.
  int column = 0; ///< Its column in the formation, counting from the left and starting at 0.
};

/// How many points an invader is worth.
///
/// The higher a kind starts in the formation, the more it's worth.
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
