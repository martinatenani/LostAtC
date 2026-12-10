#include "player.h"
#include "const.h"
#include "audio.h"
#include <stdio.h>

static const SoundId PLAYER_SHOOT_SOUNDS[] = { SOUND_SHOOT };
static const SoundId PLAYER_FUEL_SOUNDS[] = { SOUND_REFUEL };
static const SoundId PLAYER_ENGINE_SOUNDS[] = { SOUND_ENGINE };

static const AudioClip PLAYER_SHOOT_CLIP = {
    .sounds = PLAYER_SHOOT_SOUNDS,
    .soundCount = 1,
    .interval = 0.08f,
    .pitchMin = 0.96f,
    .pitchMax = 1.04f,
    .loop = true
};

static const AudioClip PLAYER_FUEL_CLIP = {
    .sounds = PLAYER_FUEL_SOUNDS,
    .soundCount = 1,
    .interval = 0.08f,
    .pitchMin = 0.96f,
    .pitchMax = 1.04f,
    .loop = true
};

static const AudioClip PLAYER_ENGINE_CLIP = {
    .sounds = PLAYER_ENGINE_SOUNDS,
    .soundCount = 1,
    .interval = 0.08f,
    .pitchMin = 0.96f,
    .pitchMax = 1.04f,
    .loop = true
};

void player_spawn(Player* player, Vector2 position, size_t lives, Renderer* renderer, SpriteId spriteId) {
    if (!player) return;

    entity_init(&player->base);
    player->base.position = position;
    player->base.size = (Vector2){70.0f, 70.0f};
    player->base.speed = 100.0f;

    // Set position and size first so sprite fields start with valid dimensions
    entity_init_visuals(&player->base, renderer, spriteId, WHITE);
    
    anim_init(&player->animator, &PLAYER_IDLE_CLIP);
    player->base.sprite.spriteId = anim_current_sprite(&player->animator, spriteId);

    audio_clip_init(&player->shoot_audio, &PLAYER_SHOOT_CLIP);
    audio_clip_init(&player->gain_fuel_audio, &PLAYER_FUEL_CLIP);
    audio_clip_init(&player->engine_audio, &PLAYER_ENGINE_CLIP);

    entity_update_visuals(&player->base);

    player->fire_interval = 0.03f;
    player->fire_cd = 0.0f;
    
    player->lives = lives;
    player->score = 0;
    
    player->max_fuel = 50.0f;
    player->current_fuel = player->max_fuel;
    player->fuel_burn_rate = 5.0f;

    player->invulnerable_duration = 1.2f;
    player->invulnerable_timer = 0.0f;

    player->isAlive = true;
}

void player_update(Player* player, Controls* controls, Audio* audio, float dt) {
    if (!player) return;
    if(!player->isAlive) return; //do not update the player if we are dead

    //count fire cooldowns
    if (player->fire_cd > 0.0f) {
        player->fire_cd -= dt;
        if (player->fire_cd < 0.0f) {
            player->fire_cd = 0.0f;
        }
    }

    //count invulnerability timer
    if(player->invulnerable_timer > 0.0f){
        player->invulnerable_timer -= dt;
        if(player->invulnerable_timer < 0.0f){
            player->invulnerable_timer = 0.0f;
        }
    }

    if (controls) {
        entity_update(&player->base, controls, dt);
    }

    anim_update(&player->animator, dt);
    audio_clip_update(&player->shoot_audio, dt);
    audio_clip_update(&player->gain_fuel_audio, dt);
    audio_clip_update(&player->engine_audio, dt);

    if (audio && player_has_fuel(player)) {
        audio_clip_trigger(&player->engine_audio, audio);
    }
    
    // Keep sprite transform synced with entity base
    player->base.sprite.position = player->base.position;
    player->base.sprite.size = player->base.size;
    player->base.sprite.rotation = player->base.rotation;
    player->base.sprite.spriteId = anim_current_sprite(&player->animator, player->base.sprite.spriteId);

    //fuel update
    //printf("Fuel is: %.1f\n", player->current_fuel);
    if (player->current_fuel > 0.0f) {
        player->current_fuel -= player->fuel_burn_rate * dt;
        if (player->current_fuel < 0.0f) {
            player->current_fuel = 0.0f;
        }
    }

    //pfuel absence slows player and impedes shooting
    bool has_fuel = player_has_fuel(player);
    float effective_speed = has_fuel ? player->base.speed : (player->base.speed * 0.35f);

    if (controls) {
        float prev_speed = player->base.speed;
        player->base.speed = effective_speed;
        entity_update(&player->base, controls, dt);
        player->base.speed = prev_speed;
    }
}

void player_draw(Player* player, Color color) {
    if (!player) return;

    Color playerDrawColor = color;
    if(player_is_invulnerable(player)){
        int blink = (int)(player->invulnerable_timer * 10.0f);
        if(blink%2 == 0){
            playerDrawColor = Fade(color, 0.30f);
        }
    }

    player->base.sprite.spriteId = anim_current_sprite(&player->animator, player->base.sprite.spriteId);
    player->base.sprite.tint = playerDrawColor;
    entity_update_visuals(&player->base);
    entity_draw(&player->base);
}

bool player_can_shoot(const Player *player, const Controls *controls){
    if (!player || !controls) return false;
    if(!player->isAlive || !player_has_fuel(player)) return false;
    return controls->shootPressed && player->fire_cd <= 0.0f;
}

void player_on_shoot(Player *player, Audio* audio){
    if (!player) return;
    player->fire_cd = player->fire_interval;
    audio_clip_trigger(&player->shoot_audio, audio);
}

Vector2 player_muzzle_pos(const Player *player){
    if (!player) return (Vector2){0.0f, 0.0f};
    return (Vector2){
        player->base.position.x,
        player->base.position.y - player->base.size.y * 0.5f - 8.0f
    };
}

bool player_is_invulnerable(const Player* player){
    return player != NULL && player->invulnerable_timer>0.0f;
}

void player_take_dmg(Player* player, float dmg){
    if(player == NULL || !player->isAlive || player_is_invulnerable(player)) return;

    printf("Player took damage!");

    if(player->lives <= dmg){
        player->lives = 0;
        player->isAlive = false;
    }else{
        player->lives -= dmg;
        player->invulnerable_timer = player->invulnerable_duration;
    }

}

void player_add_fuel(Player* player, Audio* audio,float amount) {
    if (!player || !player->isAlive || amount <= 0.0f) return;

    player->current_fuel += amount;
    if (player->current_fuel > player->max_fuel) {
        player->current_fuel = player->max_fuel;
    }

    audio_clip_trigger(&player->gain_fuel_audio, audio);
}

bool player_has_fuel(const Player* player) {
    return player != NULL && player->current_fuel > 0.0f;
}