#ifndef MIXER_H_
#define MIXER_H_

#include <stdint.h>

namespace SDLWrap {

class Chunk;
class Music;

/// Plays sounds and music.
///
/// Each sound plays on its own channel, so several can play at once. Music is separate: there's
/// only one piece at a time, and the channel functions don't affect it.
class Mixer {
public:
  /// Opens the audio device.
  ///
  /// @param frequency How many samples per second, like 44100.
  /// @param format The format of the samples, like `AUDIO_S16SYS`.
  /// @param channels 1 for mono or 2 for stereo. These aren't the channels that sounds play on.
  /// @param chunksize How many samples to prepare at a time. Fewer makes sounds start sooner, but
  /// too few make them stutter.
  /// @throws Error If the audio device can't be opened.
  Mixer(int frequency, uint16_t format, int channels, int chunksize);
  /// Closes the audio device.
  ~Mixer();

  // Opens and closes the audio device, so there must only ever be one
  Mixer(const Mixer&) = delete;
  Mixer& operator=(const Mixer&) = delete;

  /// Sets how loud all channels are. Music isn't affected.
  ///
  /// @param volume From 0 for silent to 1 for as loud as the sound files are.
  void set_volume(float volume);

  /// Plays a sound. If that fails, it only logs an error.
  ///
  /// @param channel The channel to play it on, or -1 for the first free one. A sound that is
  /// already playing there stops.
  /// @param chunk The sound. Destroying it stops it.
  /// @param loops How many more times to play it after the first, or -1 to keep going.
  /// @return The channel it plays on, or -1 if it couldn't be played.
  int play_channel(int channel, const Chunk& chunk, int loops = 0);
  /// Pauses the sound on a channel.
  ///
  /// @param channel The channel, or -1 for all of them.
  void pause_channel(int channel = -1);
  /// Continues a paused sound where it left off.
  ///
  /// @param channel The channel, or -1 for all of them.
  void resume_channel(int channel = -1);
  /// Stops the sound on a channel. It can't be resumed.
  ///
  /// @param channel The channel, or -1 for all of them.
  void halt_channel(int channel = -1);
  /// Checks if a channel is paused.
  ///
  /// @param channel The channel, or -1 for all of them.
  /// @return 1 if it's paused and 0 if not. For -1, how many channels are paused.
  int channel_paused(int channel) const;
  /// Checks if a channel is playing. A paused one counts too.
  ///
  /// @param channel The channel, or -1 for all of them.
  /// @return 1 if it's playing and 0 if not. For -1, how many channels are playing.
  int channel_playing(int channel = -1) const;

  /// Plays music, and stops what was playing before. If that fails, it only logs an error.
  ///
  /// @param music The music. Destroying it stops it.
  /// @param loops -1 to keep going, or 0 to play it once.
  void play_music(const Music& music, int loops = -1);
  /// Whether there is music playing. Paused music counts too.
  bool playing_music() const;
  /// Whether the music is paused.
  bool is_music_paused() const;
  /// Pauses the music.
  void pause_music();
  /// Continues paused music where it left off.
  void resume_music();
  /// Starts the music again from the beginning.
  void rewind_music();
  /// Stops the music. It can't be resumed.
  void halt_music();
};

} // namespace SDLWrap

#endif // MIXER_H_
