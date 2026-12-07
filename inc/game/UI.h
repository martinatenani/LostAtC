#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "raylib.h"
#include "render.h"
#include "const.h"

typedef struct {
    int score;
    int lives;
    bool game_over;
    int padding;
    int font_size;

    Renderer* renderer;
    RenderObject visuals;
} Hud;

void ui_init(Hud *hud, Renderer* renderer, SpriteId spriteId, int padding, int font_size);
void ui_update(Hud *hud, int score, int lives);
void ui_draw(const Hud *hud, int screen_w, int screen_h);

#endif //UI_H