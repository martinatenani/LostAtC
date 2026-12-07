#include "bg.h"
#include <math.h>

void bg_init(ScrollBg* bg, SpriteId SpriteId, float tile_w, float tile_h, float speed){
    if(!bg) return;
    bg->spriteId = SpriteId;
    bg->tile_w = tile_w;
    bg->tile_h = tile_h;
    bg->scroll_y = 0.0f;
    bg->scroll_speed = speed;
}
void bg_update(ScrollBg* bg, float dt){
    if(!bg) return;
    bg->scroll_y += bg->scroll_speed * dt;
    if(bg->tile_h>0.0f){
        bg->scroll_y = fmodf(bg->scroll_y, bg->tile_h);
        if(bg->scroll_y < 0.0f){
            bg->scroll_y += bg->tile_h;
        }
    }
}

void bg_draw(ScrollBg* bg, Renderer* renderer, int screen_w, int screen_h) {
    if (!bg || !renderer) return;
    if (bg->spriteId < 0 || bg->spriteId >= SPRITE_COUNT) return;
    if (bg->tile_w <= 0.0f || bg->tile_h <= 0.0f) return;

    float start_y = bg->scroll_y - bg->tile_h;

    for (float y = start_y; y < (float)screen_h; y += bg->tile_h) {
        for (float x = 0.0f; x < (float)screen_w; x += bg->tile_w) {
            RenderObject tile = {
                .position = { x + bg->tile_w * 0.5f, y + bg->tile_h * 0.5f },
                .size     = { bg->tile_w, bg->tile_h },
                .rotation = 0.0f,
                .spriteId = bg->spriteId,
                .tint     = WHITE
            };
            renderer_drawObject(renderer, &tile);
        }
    }
}
