#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"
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
    bool isAlive;
}Player;

/// @brief Spawn a player
/// @param player 
/// @param position 
/// @param lives 
void player_spawn(Player* player, Vector2 position, size_t lives, Renderer* renderer, SpriteId spriteId);

/// @brief Update the player
/// @param player 
/// @param dt 
void player_update(Player* player, Controls* controls, float dt);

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
void player_on_shoot(Player *player);

/// @brief Set the position of the muzzle
/// @param player 
/// @return 
Vector2 player_muzzle_pos(const Player *player);

#endif //PLAYER_H