#include "audio.h"

void audio_init(Audio* audio) {
    if (!audio) return;

    *audio = (Audio){0};
    audio->activeTrack = MUSIC_NONE;
    audio->masterVolume = 1.0f;
    audio->sfxVolume = 0.7f;
    audio->musicVolume = 0.35f;

    InitAudioDevice();
    audio->ready = IsAudioDeviceReady();
    SetMasterVolume(audio->masterVolume);
}

void audio_shutdown(Audio* audio) {
    if (!audio) return;

    for (int i = 0; i < MUSIC_COUNT; ++i) {
        if (audio->trackLoaded[i]) {
            StopMusicStream(audio->tracks[i]);
            UnloadMusicStream(audio->tracks[i]);
            audio->trackLoaded[i] = false;
        }
    }

    for (int i = 0; i < SOUND_COUNT; ++i) {
        if (audio->loaded[i]) {
            UnloadSound(audio->sounds[i]);
            audio->loaded[i] = false;
        }
    }

    if (audio->ready) {
        CloseAudioDevice();
        audio->ready = false;
    }
}

void audio_load_sound(Audio* audio, SoundId id, const char* path) {
    if (!audio || !audio->ready || !path) return;
    if (id < 0 || id >= SOUND_COUNT) return;

    if (audio->loaded[id]) {
        UnloadSound(audio->sounds[id]);
        audio->loaded[id] = false;
    }

    Sound s = LoadSound(path);
    if (s.frameCount > 0) {
        audio->sounds[id] = s;
        SetSoundVolume(audio->sounds[id], audio->sfxVolume);
        audio->loaded[id] = true;
    }
}

void audio_playObject(const Audio* audio, const SoundObject* obj) {
    if (!audio || !obj || !audio->ready) return;
    if (obj->soundId < 0 || obj->soundId >= SOUND_COUNT) return;
    if (!audio->loaded[obj->soundId]) return;

    Sound s = audio->sounds[obj->soundId];
    float vol = (obj->volume > 0.0f) ? obj->volume : audio->sfxVolume;
    float pitch = (obj->pitch > 0.0f) ? obj->pitch : 1.0f;

    SetSoundVolume(s, vol);
    SetSoundPitch(s, pitch);
    PlaySound(s);
}

void audio_play_sound(const Audio* audio, SoundId id) {
    SoundObject obj = {
        .soundId = id,
        .pitch = 1.0f,
        .volume = 0.0f
    };
    audio_playObject(audio, &obj);
}

void audio_load_music(Audio* audio, MusicId id, const char* path, bool loop) {
    if (!audio || !audio->ready || !path) return;
    if (id < 0 || id >= MUSIC_COUNT) return;

    if (audio->trackLoaded[id]) {
        UnloadMusicStream(audio->tracks[id]);
        audio->trackLoaded[id] = false;
    }

    Music m = LoadMusicStream(path);
    if (m.ctxData != NULL) {
        m.looping = loop;
        SetMusicVolume(m, audio->musicVolume);
        audio->tracks[id] = m;
        audio->trackLoaded[id] = true;
    }
}

void audio_play_music(Audio* audio, MusicId id) {
    if (!audio || !audio->ready) return;
    if (id < 0 || id >= MUSIC_COUNT) return;
    if (!audio->trackLoaded[id]) return;

    if (audio->activeTrack != MUSIC_NONE && audio->activeTrack != id && audio->trackLoaded[audio->activeTrack]) {
        StopMusicStream(audio->tracks[audio->activeTrack]);
    }

    audio->activeTrack = id;
    SetMusicVolume(audio->tracks[id], audio->musicVolume);
    PlayMusicStream(audio->tracks[id]);
}

void audio_update(Audio* audio) {
    if (!audio || !audio->ready) return;
    if (audio->activeTrack != MUSIC_NONE && audio->activeTrack < MUSIC_COUNT && audio->trackLoaded[audio->activeTrack]) {
        UpdateMusicStream(audio->tracks[audio->activeTrack]);
    }
}

/* Per-entity emitter (mirrors Animator) */
void emitter_init(SoundEmitter* emitter, const AudioClip* clip) {
    if (!emitter) return;
    emitter->clip = clip;
    emitter->timer = 0.0f;
    emitter->cooldown = 0.0f;
}

void emitter_update(SoundEmitter* emitter, float dt) {
    if (!emitter) return;
    emitter->timer += dt;
    if (emitter->cooldown > 0.0f) {
        emitter->cooldown -= dt;
        if (emitter->cooldown < 0.0f) {
            emitter->cooldown = 0.0f;
        }
    }
}

void emitter_trigger(SoundEmitter* emitter, const Audio* audio) {
    if (!emitter || !emitter->clip || !audio) return;
    if (emitter->cooldown > 0.0f) return;

    emitter->cooldown = emitter->clip->cooldown;

    float pitch = emitter->clip->pitchMin;
    if (emitter->clip->pitchMax > emitter->clip->pitchMin) {
        int lo = (int)(emitter->clip->pitchMin * 100.0f);
        int hi = (int)(emitter->clip->pitchMax * 100.0f);
        if (hi > lo) {
            pitch = (float)GetRandomValue(lo, hi) / 100.0f;
        }
    }

    SoundObject obj = {
        .soundId = emitter->clip->soundId,
        .pitch = pitch,
        .volume = 0.0f
    };
    audio_playObject(audio, &obj);
}