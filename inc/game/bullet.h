#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "entity.h"

typedef struct bullet{
    Entity base;
    float damage;
    Vector2 velocity;
    bool from_enemy;
}Bullet;

//TODO: these could be moved inside entity i think, making them generic.

/// @brief Spawn a bullet.
/// @param bullet 
/// @param position 
/// @param speed 
/// @param hp 
void bullet_spawn(Bullet* bullet, Vector2 position, float speed, float damage, Renderer* renderer, SpriteId spriteId);

/// @brief
/// @param bullet 
/// @param dt 
void bullet_update(Bullet* bullet, float dt);

/// @brief 
/// @param bullet 
/// @param color 
void bullet_draw(Bullet* bullet, Color color);

/// @brief 
/// @param bullet 
/// @return 
bool  check_out_of_bounds_bullet(Bullet* bullet);

#endif //BULLET_H