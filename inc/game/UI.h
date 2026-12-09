#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "raylib.h"
#include "render.h"
#include "const.h"
#include "player.h"

typedef struct {
    int score;
    int lives;
    bool game_over;
    int padding;
    int font_size;

    Renderer* renderer;
    const Player* player;
    RenderObject visuals;
} Hud;

void ui_init(Hud *hud, Renderer* renderer, const Player* player, SpriteId spriteId, int padding, int font_size);
void ui_update(Hud *hud, int score, int lives);
void ui_draw(const Hud *hud, Renderer* atlasRenderer, int screen_w, int screen_h);
void ui_empty_fuel(const Hud* hud, Vector2 position);
#endif //UI_H