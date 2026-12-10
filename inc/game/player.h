#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"
#include "audio.h"
#include <stdlib.h>

typedef struct player{
    Entity base;
    //these could be moved into stats for this player
    size_t lives;
    size_t score;
    
    float fire_cd;
    float fire_interval;

    float max_fuel;
    float current_fuel;
    float fuel_burn_rate;
    
    float invulnerable_timer;
    float invulnerable_duration;
    
    bool isAlive;
    Animator animator;
    AudioPlayer shoot_audio;
    AudioPlayer gain_fuel_audio;
    AudioPlayer engine_audio;
}Player;

static const SpriteId PLAYER_IDLE_FRAMES[] = {
    SPRITE_PLAYER_0,
    SPRITE_PLAYER_1,
    SPRITE_PLAYER_2,
    //add more sprites
};

static const AnimationClip PLAYER_IDLE_CLIP = {
    .frames = PLAYER_IDLE_FRAMES,
    .frameCount = sizeof(PLAYER_IDLE_FRAMES) / sizeof(PLAYER_IDLE_FRAMES[0]),
    .frameDuration = 0.10f,
    .loop = true
};

/// @brief Spawn a player
/// @param player 
/// @param position 
/// @param lives 
void player_spawn(Player* player, Vector2 position, size_t lives, Renderer* renderer, SpriteId spriteId);

/// @brief Update the player
/// @param player 
/// @param dt 
void player_update(Player* player, Controls* controls, Audio* audio, float dt);

/// @brief Draw the player
/// @param player 
/// @param color 
void player_draw(Player* player, Color color);

/// @brief Shooting is enabled.
/// @param player 
/// @param controls 
/// @return 
bool player_can_shoot(const Player *player, const Controls *controls);

/// @brief What happens while shooting
/// @param player 
void player_on_shoot(Player *player, Audio* audio);

/// @brief Set the position of the muzzle
/// @param player 
/// @return 
Vector2 player_muzzle_pos(const Player* player);

bool player_is_invulnerable(const Player* player);

void player_take_dmg(Player* player, float dmg);

void player_add_fuel(Player* player, Audio* audio, float amount);

bool player_has_fuel(const Player* player);

#endif //PLAYER_H