#ifndef MARCH_H_
#define MARCH_H_

#include <array>
#include <optional>

namespace invaders {

/// Decides when the next note of the marching beat plays, and which one.
///
/// Like in the original game, it has its own clock, so it isn't exactly in step with the invaders.
class March {
public:
  static constexpr int note_count = 4; ///< How many notes there are. They play in turn.

  /// How many seconds there are between two notes.
  ///
  /// @param invaders How many invaders are left. The fewer, the faster it goes.
  static constexpr float interval(int invaders) {
    struct Tempo {
      int invaders;
      int frames;
    };
    // The original's table. Each tempo is for at least that many invaders, at 60 fps
    constexpr std::array tempos{Tempo{50, 52}, Tempo{43, 46}, Tempo{36, 39}, Tempo{28, 34},
                                Tempo{22, 28}, Tempo{17, 24}, Tempo{13, 21}, Tempo{10, 19},
                                Tempo{8, 16},  Tempo{7, 14},  Tempo{6, 13},  Tempo{5, 12},
                                Tempo{4, 11},  Tempo{3, 9},   Tempo{2, 7},   Tempo{1, 5}};
    for (const Tempo& tempo : tempos) {
      if (invaders >= tempo.invaders) {
        return static_cast<float>(tempo.frames) / 60.0f;
      }
    }
    return static_cast<float>(tempos.back().frames) / 60.0f;
  }

  /// Counts the time until the next note.
  ///
  /// @param invaders How many invaders are left. Without any, it stays quiet.
  /// @param dt The time since the last update, in seconds.
  /// @return The note to play now, from 0 to note_count - 1, or nothing if it isn't time yet.
  std::optional<int> update(int invaders, float dt) {
    if (invaders == 0) {
      return std::nullopt;
    }
    elapsed_ += dt;
    if (elapsed_ < interval(invaders)) {
      return std::nullopt;
    }
    elapsed_ = 0.0f;

    const int note = next_note_;
    next_note_ = (next_note_ + 1) % note_count;
    return note;
  }

private:
  // Seconds since the last note
  float elapsed_ = 0.0f;
  int next_note_ = 0;
};

} // namespace invaders

#endif // MARCH_H_
