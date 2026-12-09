#ifndef BULLET_H
#define BULLET_H

#include "raylib.h"
#include "entity.h"

typedef struct bullet{
    Entity base;
    float damage;
    Vector2 velocity;
    bool from_enemy;
    bool isExploding;
    Animator animator;
}Bullet;

static const SpriteId BULLET_FLY_FRAMES[] = {
    SPRITE_BULLET
};

static const AnimationClip BULLET_FLY_CLIP = {
    .frames = BULLET_FLY_FRAMES,
    .frameCount = sizeof(BULLET_FLY_FRAMES)/sizeof(BULLET_FLY_FRAMES[0]),
    .frameDuration = 0.10f,
    .loop = true
};

static const SpriteId BULLET_EXPLOSION_FRAMES[] = {
    SPRITE_BULLET_EXPLOSION_0,
    SPRITE_BULLET_EXPLOSION_1,
    SPRITE_BULLET_EXPLOSION_2,
    SPRITE_BULLET_EXPLOSION_3,
    SPRITE_BULLET_EXPLOSION_4,
    SPRITE_BULLET_EXPLOSION_5,
    //add more sprites
};

static const AnimationClip BULLET_EXPLOSION_CLIP = {
    .frames = BULLET_EXPLOSION_FRAMES,
    .frameCount = sizeof(BULLET_EXPLOSION_FRAMES) / sizeof(BULLET_EXPLOSION_FRAMES[0]),
    .frameDuration = 0.10f,
    .loop = false
};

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


void bullet_start_explosion(Bullet* bullet);
#endif //BULLET_H