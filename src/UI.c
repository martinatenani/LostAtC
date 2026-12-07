#include "UI.h"

void ui_init(Hud *hud, Renderer* renderer, SpriteId spriteId, int padding, int font_size){
    if (!hud) return;
    hud->score = 0;
    hud->lives = 0;
    hud->game_over = false;
    hud->padding = padding;
    hud->font_size = font_size;

    Rectangle frame = renderer->frames[spriteId];

    RenderObject ro = {
        .position = { (frame.width*0.5), (float)screenHeight - (frame.height)*0.5f }, //pivot is set in the center
        .size = { frame.width, frame.height },
        .rotation = 0.0f,
        .spriteId = spriteId,
        .tint = WHITE,
    };

    hud->renderer = renderer;
    hud->visuals = ro;
}

void ui_update(Hud *hud, int score, int lives){
    if (!hud) return;
    hud->score = score;
    hud->lives = lives;
    hud->game_over = (lives <= 0);
}

void ui_draw(const Hud *hud, int screen_w, int screen_h){
    if(!hud) return;
    renderer_drawObject(hud->renderer, &hud->visuals);

    /*
    int pad = hud->padding;
    int font_size = hud->font_size;
    int line_gap = 6;
    int line_step = font_size + line_gap;

    // Two text lines plus top/bottom padding
    int bar_height = (pad * 2) + (font_size * 2) + line_gap;
    int bar_y = screen_h - bar_height;

    DrawRectangle(0, bar_y, screen_w, bar_height, LIGHTGRAY);
    DrawLine(0, bar_y, screen_w, bar_y, GRAY);

    int score_y = bar_y + pad;
    int lives_y = score_y + line_step;

    DrawText(TextFormat("SCORE: %06d", hud->score), pad, score_y, font_size, DARKGRAY);
    DrawText(TextFormat("LIVES: %d", hud->lives), pad, lives_y, font_size, MAROON);

    if (hud->game_over) {
        const char *msg = "GAME OVER";
        int banner_font = font_size * 2;
        int text_w = MeasureText(msg, banner_font);
        int x = (screen_w - text_w) / 2;
        int y = (screen_h - banner_font) / 2;

        DrawRectangle(x - 20, y - 12, text_w + 40, banner_font + 24, Fade(BLACK, 0.65f));
        DrawText(msg, x, y, banner_font, RAYWHITE);
    }
    s*/
}