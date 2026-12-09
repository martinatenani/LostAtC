#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"
#include "raylib.h"
#include <stddef.h>

typedef struct enemy{
    Entity base;
    Animator animator;
    float hp;
    size_t value;
    float shoot_timer;
    float shoot_interval;
}Enemy;

static const SpriteId ENEMY_FLY_FRAMES[]={
    SPRITE_ENEMY,
    //more sprite id entries for the animations
};

static const AnimationClip ENEMY_FLY_CLIP = {
    .frames = ENEMY_FLY_FRAMES,
    .frameCount = sizeof(ENEMY_FLY_FRAMES) /sizeof(ENEMY_FLY_FRAMES[0]),
    .frameDuration = 0.12f,
    .loop = true
};

void enemy_spawn(Enemy* enemy, Vector2 position, float speed, float hp, Renderer* renderer, SpriteId spriteId);
void enemy_update(Enemy* enemy, float dt);
void enemy_draw(Enemy* enemy, Color color);
bool check_out_of_bounds_enemy(Enemy* enemy);

#endif //ENEMY_H