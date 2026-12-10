#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"
#include <stdbool.h>

typedef enum {
    SOUND_SHOOT = 0,
    SOUND_EXPLODE,
    SOUND_REFUEL,
    SOUND_PLAYER_HIT,
    SOUND_ENGINE,
    SOUND_COUNT
} SoundId;

typedef enum {
    MUSIC_NONE = -1,
    MUSIC_GAMEPLAY = 0,
    MUSIC_COUNT
} MusicId;

typedef struct audio_object {
    SoundId soundId;
    float pitch;
    float volume;
} AudioObject;

typedef struct audio {
    Sound sounds[SOUND_COUNT];
    Music tracks[MUSIC_COUNT];
    MusicId currentTrack;
} Audio;

typedef struct audio_clip {
    const SoundId* sounds;
    int soundCount;
    float interval;
    float pitchMin;
    float pitchMax;
    bool loop;
} AudioClip;

typedef struct audio_player {
    const AudioClip* clip;
    float timer;
    int currentIndex;
    bool finished;
    bool triggerReady;
} AudioPlayer;

void audio_init(Audio* audio, const char* baseDir);
void audio_shutdown(Audio* audio);
void audio_update(Audio* audio);
void audio_playObject(const Audio* audio, const AudioObject* obj);
void audio_playMusic(Audio* audio, MusicId id);

void audio_clip_init(AudioPlayer* player, const AudioClip* clip);
void audio_clip_set(AudioPlayer* player, const AudioClip* clip, bool resetIfSame);
void audio_clip_update(AudioPlayer* player, float dt);
void audio_clip_trigger(AudioPlayer* player, const Audio* audio);

#endif