// Plays the game's MIDI music with a small set of instruments made of sine waves.

#include "music.h"

#include <algorithm>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <vector>

const float TURN = 6.2831853f;
const int CHANNELS = 16;
const int DRUM_CHANNEL = 9;
const int LEFT_ECHO = MUSIC_RATE * 83 / 1000;
const int RIGHT_ECHO = MUSIC_RATE * 109 / 1000;

const int SINE_SIZE = 4096;
static float sines[SINE_SIZE];

namespace {

struct MidiEvent {
  int64_t tick;
  unsigned char status;
  unsigned char first;
  unsigned char second;
  int tempo;
};

// How an instrument sounds: how strong its overtones are, and how it swells and dies away, in seconds.
struct Instrument {
  float overtones[6];
  float attack;
  float decay;
  float sustain;
  float release;
  float tremble;
};

static const Instrument piano = {{1, 0.45f, 0.25f, 0.12f, 0.06f, 0.03f}, 0.003f, 0.9f, 0, 0.2f, 0};
static const Instrument bell = {{1, 0.1f, 0.35f, 0.05f, 0.12f, 0.02f}, 0.002f, 1.2f, 0, 0.6f, 0};
static const Instrument organ = {{1, 0.7f, 0.4f, 0.35f, 0.1f, 0.15f}, 0.01f, 1, 1, 0.08f, 0};
static const Instrument bass = {{1, 0.6f, 0.3f, 0.1f, 0.05f, 0}, 0.005f, 0.6f, 0.25f, 0.1f, 0};
static const Instrument strings = {{1, 0.55f, 0.4f, 0.25f, 0.18f, 0.1f}, 0.12f, 1, 1, 0.35f, 0.004f};
static const Instrument plucked = {{1, 0.5f, 0.2f, 0.12f, 0.05f, 0.02f}, 0.002f, 0.45f, 0, 0.3f, 0};
static const Instrument timpani = {{1, 0.5f, 0.15f, 0.08f, 0, 0}, 0.002f, 0.7f, 0, 0.5f, 0};
static const Instrument choir = {{1, 0.3f, 0.12f, 0.05f, 0.02f, 0}, 0.15f, 1, 1, 0.45f, 0.006f};
static const Instrument brass = {{1, 0.8f, 0.65f, 0.45f, 0.3f, 0.2f}, 0.04f, 0.5f, 0.8f, 0.12f, 0.002f};
static const Instrument reed = {{0.7f, 1, 0.75f, 0.4f, 0.2f, 0.1f}, 0.03f, 0.5f, 0.85f, 0.1f, 0.003f};
static const Instrument flute = {{1, 0.2f, 0.06f, 0.02f, 0, 0}, 0.05f, 0.5f, 0.9f, 0.12f, 0.005f};

static const Instrument &ChooseInstrument(int program) {
  if (program == 44) {
    return strings;
  } else if (program == 45 || program == 46) {
    return plucked;
  } else if (program == 47) {
    return timpani;
  } else if (program >= 52 && program <= 54) {
    return choir;
  }
  const Instrument *families[16] = {&piano, &bell,  &organ, &plucked, &bass,    &strings, &strings, &brass,
                                    &reed,  &flute, &organ, &strings, &strings, &plucked, &timpani, &strings};
  return *families[program >> 3];
}

struct Channel {
  int program = 0;
  float volume = 100 / 127.0f;
  float expression = 1;
  float pan = 0.5f;
  float bend = 1;
  float vibrato = 0;
};

struct Voice {
  int channel;
  int note;
  float loudness;
  float frequency;
  const Instrument *instrument;
  float phase;
  float age;
  float released_at;
  float level;
};

static unsigned int ReadBig(const unsigned char *data, int count) {
  unsigned int value = 0;
  for (int i = 0; i < count; i++) {
    value = value << 8 | data[i];
  }
  return value;
}

static int ReadLength(const unsigned char *data, int size, int *position) {
  int value = 0;
  while (*position < size) {
    int part = data[(*position)++];
    value = value << 7 | (part & 127);
    if (part < 128) {
      break;
    }
  }
  return value;
}

static void ReadTrack(const unsigned char *data, int size, std::vector<MidiEvent> *events) {
  int position = 0;
  int64_t tick = 0;
  int status = 0;

  while (position < size) {
    tick += ReadLength(data, size, &position);
    if (position >= size) {
      return;
    }
    if (data[position] >= 128) {
      status = data[position++];
    }
    if (status == 0xff) {
      int kind = position < size ? data[position++] : 0;
      int length = ReadLength(data, size, &position);
      if (kind == 0x51 && length == 3 && position + 3 <= size) {
        events->push_back({tick, 0xff, 0, 0, (int)ReadBig(data + position, 3)});
      }
      position += length;
    } else if (status == 0xf0 || status == 0xf7) {
      position += ReadLength(data, size, &position);
    } else {
      int kind = status >> 4;
      int count = kind == 12 || kind == 13 ? 1 : 2;
      if (position + count > size) {
        return;
      }
      events->push_back(
          {tick, (unsigned char)status, data[position], count == 2 ? data[position + 1] : (unsigned char)0, 0});
      position += count;
    }
  }
}

// A drum is a falling tone with some noise.
static float DrumSample(int note, float age, float noise) {
  if (note <= 36) {
    return sinf(TURN * (45 * age + 3.2f * (1 - expf(-age * 30)))) * expf(-age * 9) * 1.4f;
  } else if (note <= 40) {
    return (noise * 0.8f + sinf(TURN * 190 * age) * 0.5f) * expf(-age * 18);
  } else if (note == 42 || note == 44) {
    return noise * expf(-age * 60) * 0.5f;
  } else if (note == 46) {
    return noise * expf(-age * 12) * 0.5f;
  } else if (note == 49 || note == 57 || note == 51) {
    return noise * expf(-age * 3) * 0.6f;
  }
  return noise * expf(-age * 40) * 0.35f;
}

static void AddVoice(Voice *voice, const Channel &channel, float *output) {
  const Instrument &instrument = *voice->instrument;
  const float step = 1.0f / MUSIC_RATE;
  float loudness = voice->loudness * channel.volume * channel.expression * 0.16f;
  float left = loudness * cosf(channel.pan * TURN / 4);
  float right = loudness * sinf(channel.pan * TURN / 4);
  float shake = 1 + (instrument.tremble + channel.vibrato * 0.006f) * sinf(TURN * 5.5f * voice->age);
  float frequency = voice->frequency * channel.bend * shake;
  int overtone_count = 0;
  while (overtone_count < 6 && frequency * (overtone_count + 1) < MUSIC_RATE / 2) {
    overtone_count++;
  }

  static unsigned int noise_state = 1;
  for (int i = 0; i < MUSIC_BLOCK; i++) {
    float sample = 0;
    if (voice->channel == DRUM_CHANNEL) {
      noise_state = noise_state * 1664525 + 1013904223;
      sample = DrumSample(voice->note, voice->age, (int)noise_state / 2147483648.0f) * 2;
      voice->level = voice->age < 2 ? 1.0f : 0.0f;
    } else {
      float wave = voice->phase * SINE_SIZE;
      for (int k = 0; k < overtone_count; k++) {
        sample += instrument.overtones[k] * sines[(int)(wave * (k + 1)) & (SINE_SIZE - 1)];
      }
      if (voice->released_at >= 0) {
        voice->level -= voice->level * step * 5 / instrument.release;
      } else if (voice->age < instrument.attack) {
        voice->level = voice->age / instrument.attack;
      } else {
        voice->level += (instrument.sustain - voice->level) * step * 2.5f / instrument.decay;
      }
      sample *= voice->level;
      voice->phase += frequency * step;
      voice->phase -= floorf(voice->phase);
    }
    voice->age += step;
    output[i * 2] += sample * left;
    output[i * 2 + 1] += sample * right;
  }
}

static void ApplyEvent(const MidiEvent &event, Channel *channels, std::vector<Voice> *voices) {
  int index = event.status & 15;
  Channel &channel = channels[index];
  int kind = event.status >> 4;

  if (kind == 9 && event.second != 0) {
    float loudness = event.second / 127.0f;
    float frequency = 440 * powf(2, (event.first - 69) / 12.0f);
    voices->push_back(
        {index, event.first, loudness * loudness, frequency, &ChooseInstrument(channel.program), 0, 0, -1, 0});
  } else if (kind == 8 || kind == 9) {
    for (Voice &voice : *voices) {
      if (voice.channel == index && voice.note == event.first && voice.released_at < 0) {
        voice.released_at = voice.age;
        break;
      }
    }
  } else if (kind == 11) {
    float value = event.second / 127.0f;
    if (event.first == 1) {
      channel.vibrato = value;
    } else if (event.first == 7) {
      channel.volume = value * value;
    } else if (event.first == 10) {
      channel.pan = value;
    } else if (event.first == 11) {
      channel.expression = value * value;
    }
  } else if (kind == 12) {
    channel.program = event.first & 127;
  } else if (kind == 14) {
    channel.bend = powf(2, ((event.second << 7 | event.first) - 8192) / 8192.0f / 6);
  }
}

} // namespace

bool Music_IsMusic(const unsigned char *data, int size) { return size > 14 && memcmp(data, "MThd", 4) == 0; }

// One of the game's pieces has the softest loudness on every note, which nobody could hear. Those play at half.
static void FixSilentNotes(std::vector<MidiEvent> *events) {
  auto is_loud_note = [](const MidiEvent &event) { return event.status >> 4 == 9 && event.second > 1; };
  if (std::none_of(events->begin(), events->end(), is_loud_note)) {
    for (MidiEvent &event : *events) {
      if (event.status >> 4 == 9 && event.second == 1) {
        event.second = 64;
      }
    }
  }
}

struct MusicPlayer {
  std::vector<MidiEvent> events;
  Channel channels[CHANNELS];
  std::vector<Voice> voices;
  int division;
  double samples_per_tick;
  double last_sample = 0;
  int64_t last_tick = 0;
  size_t next_event = 0;
  int64_t rendered = 0;
  float left_echo[LEFT_ECHO] = {};
  float right_echo[RIGHT_ECHO] = {};
};

static MusicPlayer player;

void Music_Start(const unsigned char *data, int size) {
  player = MusicPlayer();
  player.division = std::max(1, (int)ReadBig(data + 12, 2) & 0x7fff);
  player.samples_per_tick = 0.5 * MUSIC_RATE / player.division;
  for (int position = 14; position + 8 <= size;) {
    int length = (int)ReadBig(data + position + 4, 4);
    position += 8;
    if (length < 0 || length > size - position) {
      length = size - position;
    }
    ReadTrack(data + position, length, &player.events);
    position += length;
  }
  std::stable_sort(player.events.begin(), player.events.end(),
                   [](const MidiEvent &a, const MidiEvent &b) { return a.tick < b.tick; });
  FixSilentNotes(&player.events);
  for (int i = 0; i < SINE_SIZE; i++) {
    sines[i] = sinf(TURN * i / SINE_SIZE);
  }
}

static void ApplyDueEvents() {
  while (player.next_event < player.events.size()) {
    const MidiEvent &event = player.events[player.next_event];
    double sample = player.last_sample + (event.tick - player.last_tick) * player.samples_per_tick;
    if (sample > player.rendered) {
      return;
    }
    player.last_sample = sample;
    player.last_tick = event.tick;
    if (event.status == 0xff) {
      player.samples_per_tick = event.tempo / 1e6 * MUSIC_RATE / player.division;
    } else {
      ApplyEvent(event, player.channels, &player.voices);
    }
    player.next_event++;
  }
}

bool Music_Continue(float *output) {
  if (player.next_event >= player.events.size() && player.voices.empty()) {
    return false;
  }
  ApplyDueEvents();
  std::fill(output, output + MUSIC_BLOCK * 2, 0.0f);
  for (Voice &voice : player.voices) {
    AddVoice(&voice, player.channels[voice.channel], output);
  }
  player.voices.erase(std::remove_if(player.voices.begin(), player.voices.end(),
                                     [](const Voice &voice) {
                                       return voice.level < 0.001f && (voice.age > 0.5f || voice.released_at >= 0);
                                     }),
                      player.voices.end());

  // A little echo, so it doesn't sound so dry.
  for (int i = 0; i < MUSIC_BLOCK; i++) {
    float &left = player.left_echo[(player.rendered + i) % LEFT_ECHO];
    float &right = player.right_echo[(player.rendered + i) % RIGHT_ECHO];
    left = output[i * 2] + left * 0.18f;
    right = output[i * 2 + 1] + right * 0.18f;
    output[i * 2] = tanhf(left * 1.6f);
    output[i * 2 + 1] = tanhf(right * 1.6f);
  }
  player.rendered += MUSIC_BLOCK;
  return true;
}
