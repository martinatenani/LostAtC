#include "audio.h"
#include <stdio.h>

void audio_init(Audio* audio, const char* baseDir) {
    if (!audio) return;

    InitAudioDevice();
    audio->currentTrack = MUSIC_NONE;

    audio->sounds[SOUND_SHOOT]      = LoadSound(TextFormat("%s/shoot1.mp3", baseDir));
    audio->sounds[SOUND_ENGINE]      = LoadSound(TextFormat("%s/engine.mp3", baseDir));
    audio->sounds[SOUND_EXPLODE]    = LoadSound(TextFormat("%s/explode.mp3", baseDir));
    audio->sounds[SOUND_REFUEL]     = LoadSound(TextFormat("%s/up.mp3", baseDir));
    audio->sounds[SOUND_PLAYER_HIT] = LoadSound(TextFormat("%s/hit.mp3", baseDir));

    audio->tracks[MUSIC_GAMEPLAY]   = LoadMusicStream(TextFormat("%s/bgm.mp3", baseDir));
    audio->tracks[MUSIC_GAMEPLAY].looping = true;
    SetMusicVolume(audio->tracks[MUSIC_GAMEPLAY], 0.35f);
}

void audio_shutdown(Audio* audio) {
    if (!audio) return;

    for (int i = 0; i < MUSIC_COUNT; ++i) {
        if (audio->tracks[i].ctxData != NULL) {
            StopMusicStream(audio->tracks[i]);
            UnloadMusicStream(audio->tracks[i]);
        }
    }

    for (int i = 0; i < SOUND_COUNT; ++i) {
        if (audio->sounds[i].frameCount > 0) {
            UnloadSound(audio->sounds[i]);
        }
    }

    CloseAudioDevice();
}

void audio_update(Audio* audio) {
    if (!audio) return;
    if (audio->currentTrack >= 0 && audio->currentTrack < MUSIC_COUNT) {
        UpdateMusicStream(audio->tracks[audio->currentTrack]);
    }
}

void audio_playObject(const Audio* audio, const AudioObject* obj) {
    if (!obj || !audio) return;
    if (obj->soundId < 0 || obj->soundId >= SOUND_COUNT) return;

    Sound sound = audio->sounds[obj->soundId];
    if (sound.frameCount == 0) return;

    SetSoundPitch(sound, (obj->pitch > 0.0f) ? obj->pitch : 1.0f);
    SetSoundVolume(sound, (obj->volume > 0.0f) ? obj->volume : 1.0f);
    PlaySound(sound);
}

void audio_playMusic(Audio* audio, MusicId id) {
    if (!audio || id < 0 || id >= MUSIC_COUNT) return;

    if (audio->currentTrack >= 0 && audio->currentTrack < MUSIC_COUNT && audio->currentTrack != id) {
        StopMusicStream(audio->tracks[audio->currentTrack]);
    }

    audio->currentTrack = id;
    PlayMusicStream(audio->tracks[id]);
}

void audio_clip_init(AudioPlayer* player, const AudioClip* clip) {
    if (player == NULL) return;
    player->clip = clip;
    player->timer = 0.0f;
    player->currentIndex = 0;
    player->finished = false;
    player->triggerReady = true;
}

void audio_clip_set(AudioPlayer* player, const AudioClip* clip, bool resetIfSame) {
    if (player == NULL) return;
    if (!resetIfSame && player->clip == clip) return;
    audio_clip_init(player, clip);
}

void audio_clip_update(AudioPlayer* player, float dt) {
    if (player == NULL || player->clip == NULL || player->finished) return;

    if (!player->triggerReady) {
        player->timer += dt;
        if (player->timer >= player->clip->interval) {
            player->timer = 0.0f;
            player->triggerReady = true;
        }
    }
}

void audio_clip_trigger(AudioPlayer* player, const Audio* audio) {
    if (!player || !player->clip || !audio || player->finished || !player->triggerReady) return;
    if (player->clip->soundCount <= 0) return;

    float pitch = player->clip->pitchMin;
    if (player->clip->pitchMax > player->clip->pitchMin) {
        int lo = (int)(player->clip->pitchMin * 100.0f);
        int hi = (int)(player->clip->pitchMax * 100.0f);
        pitch = (float)GetRandomValue(lo, hi) / 100.0f;
    }

    AudioObject obj = {
        .soundId = player->clip->sounds[player->currentIndex],
        .pitch = pitch,
        .volume = 0.7f
    };
    audio_playObject(audio, &obj);

    player->triggerReady = false;
    player->timer = 0.0f;
    player->currentIndex++;

    if (player->currentIndex >= player->clip->soundCount) {
        if (player->clip->loop) {
            player->currentIndex = 0;
        } else {
            player->currentIndex = player->clip->soundCount - 1;
            player->finished = true;
        }
    }
}