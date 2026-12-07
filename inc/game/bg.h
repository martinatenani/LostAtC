#ifndef BG_H
#define BG_H
#include "render.h"

typedef struct{
    SpriteId spriteId;
    float tile_w;
    float tile_h;
    float scroll_y;
    float scroll_speed;
}ScrollBg;

void bg_init(ScrollBg* bg, SpriteId SpriteId, float tile_w, float tile_h, float speed);
void bg_update(ScrollBg* bg, float dt);
void bg_draw(ScrollBg* bg, Renderer* renderer, int screen_w, int screen_h);

#endif //BG_H