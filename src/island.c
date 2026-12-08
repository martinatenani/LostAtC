#include "island.h"

void island_spawn(Island* island, Vector2 pos, float speed, const Renderer* renderer, SpriteId spriteId) {
    if (!island || !renderer) return;

    Rectangle frame = renderer->frames[spriteId];
    island->speed = speed;
    island->active = true;
    island->sprite = (RenderObject){
        .position = pos,
        .size     = { frame.width, frame.height },
        .rotation = 0.0f,
        .spriteId = spriteId,
        .tint     = WHITE,
    };
}

void island_update(Island* island, float dt, int screen_h, StaticPool* island_pool, size_t index) {
    if (!island || !island->active) return;

    island->sprite.position.y += island->speed * dt;

    if (island->sprite.position.y - island->sprite.size.y * 0.5f > (float)screen_h + 32.0f) {
        island->active = false;
        pool_release(island_pool, index);
    }
}

void island_draw(const Island* island, const Renderer* renderer) {
    if (!island || !island->active || !renderer) return;
    renderer_drawObject(renderer, &island->sprite);
}