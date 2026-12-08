#ifndef ISLAND_H
#define ISLAND_H

#include "render.h"
#include "pool.h"

typedef struct {
    float speed;
    bool active;
    RenderObject sprite;
} Island;

void island_spawn(Island* island, Vector2 pos, float speed, const Renderer* renderer, SpriteId spriteId);
void island_update(Island* island, float dt, int screen_h, StaticPool* island_pool, size_t index);
void island_draw(const Island* island, const Renderer* renderer);
#endif