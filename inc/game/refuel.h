#ifndef REFUEL_H
#define REFUEL_H

#include "raylib.h"
#include "entity.h"

typedef struct refuel{
    Entity base;
    float value;
    Animator animator;
    
    bool active;
    float refuel_spawn_timer;
    float refuel_spawn_interval;
}Refuel;

void refuel_spawn(Refuel* refuel, Vector2 position, float speed, float value, Renderer* renderer, SpriteId spriteId);
void refuel_update(Refuel* refuel, float dt);
void refuel_draw(Refuel* refuel, Color color);

bool check_out_of_bounds_refuel(Refuel* refuel);

#endif