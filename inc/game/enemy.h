#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"
#include "raylib.h"

typedef struct enemy{
    Entity base;
    float hp;
}Enemy;

void enemy_spawn(Enemy* enemy, Vector2 position, float speed, float hp, Renderer* renderer, SpriteId spriteId);
void enemy_update(Enemy* enemy, float dt);
void enemy_draw(Enemy* enemy, Color color);
bool check_out_of_bounds_enemy(Enemy* enemy);

#endif //ENEMY_H