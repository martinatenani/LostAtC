#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"
#include <stdlib.h>
#include <stdbool.h>

typedef enum {
    SOUND_SHOOT = 0,
    SOUND_EXPLODE,
    SOUND_REFUEL,
    SOUND_PLAYER_HIT,
    SOUND_COUNT
} SoundId;

typedef struct audio_clip {
    SoundId soundId;
    float pitchMin;
    float pitchMax;
    float cooldown;
} AudioClip;

typedef enum {
    MUSIC_NONE = -1,
    MUSIC_GAMEPLAY = 0,
    MUSIC_COUNT
} MusicId;

typedef struct sound_object {
    SoundId soundId;
    float pitch;
    float volume;
} SoundObject;

typedef struct sound_emitter {
    const AudioClip* clip;
    float timer;
    float cooldown;
} SoundEmitter;

typedef struct audio {
    Sound sounds[SOUND_COUNT];
    bool loaded[SOUND_COUNT];

    Music tracks[MUSIC_COUNT];
    bool trackLoaded[MUSIC_COUNT];
    MusicId activeTrack;

    float masterVolume;
    float sfxVolume;
    float musicVolume;
    bool ready;
} Audio;

void audio_init(Audio* audio);
void audio_shutdown(Audio* audio);
void audio_update(Audio* audio);

void audio_load_sound(Audio* audio, SoundId id, const char* path);
void audio_playObject(const Audio* audio, const SoundObject* obj);
void audio_play_sound(const Audio* audio, SoundId id);

void audio_load_music(Audio* audio, MusicId id, const char* path, bool loop);
void audio_play_music(Audio* audio, MusicId id);

void emitter_init(SoundEmitter* emitter, const AudioClip* clip);
void emitter_update(SoundEmitter* emitter, float dt);
void emitter_trigger(SoundEmitter* emitter, const Audio* audio);

#endif //AUDIO_H