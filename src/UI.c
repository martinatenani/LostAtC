#include "UI.h"
#include <math.h>

void ui_init(Hud *hud, Renderer* renderer, const Player* player, SpriteId spriteId, int padding, int font_size){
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

    hud->player = player;
}

void ui_update(Hud *hud, int score, int lives){
    if (!hud) return;
    hud->score = score;
    hud->lives = lives;
    hud->game_over = (lives <= 0);
}

void ui_draw(const Hud *hud, Renderer* atlasRenderer, int screen_w, int screen_h){
    if(!hud) return;
    renderer_drawObject(hud->renderer, &hud->visuals);

    //hud stats
    int pad = hud->padding; //general padding also used for leftmost padding
    int line_gap = 6;
    int font_size = hud->font_size;
    int ui_height = (pad * 2) + (font_size * 2) + line_gap;
    int bar_y = screen_h - ui_height;

    int line_step = font_size + line_gap;

    int lives_x = pad;
    int lives_y = hud->visuals.position.y - 15;

    int score_x = pad + 250;
    int score_y = lives_y-10;
 
    int fuel_bar_x = pad;
    int fuel_bar_y = screen_h - 31;
    int fuel_bar_w = 120;
    int fuel_bar_h = 10;

    DrawText(TextFormat("%06d", hud->score), score_x, score_y, font_size, YELLOW);

    RenderObject lives_icon = {
            .position = (Vector2){0.0f, 0.0f},
            .size = (Vector2){30.0f, 30.0f},
            .rotation = 0.0f,
            .spriteId = SPRITE_LIVES_HUD,
            .tint = WHITE
        };

    for(size_t i = 1; i <= hud->lives; ++i){
        lives_icon.position = (Vector2){pad + 30*i, lives_y};
        renderer_drawObject(atlasRenderer, &lives_icon);
    }

    //fuel bar
    float ratio = (hud->player->current_fuel > 0.0f) ? (hud->player->current_fuel / hud->player->max_fuel) : 0.0f;
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;
    DrawRectangle(fuel_bar_x, fuel_bar_y, (int)((float)fuel_bar_w * ratio), fuel_bar_h, YELLOW);

    //GAME OVER
    if (hud->game_over) {
        const char *msg = "GAME OVER";
        int banner_font = font_size * 2;
        int text_w = MeasureText(msg, banner_font);
        int x = (screen_w - text_w) / 2;
        int y = (screen_h - banner_font) / 2;

        DrawRectangle(x - 20, y - 12, text_w + 40, banner_font + 24, Fade(BLACK, 0.65f));
        DrawText(msg, x, y, banner_font, RAYWHITE);
    }
}

void ui_empty_fuel(const Hud* hud, Vector2 position) {
    if (!hud) return;

    const char* text = "EMPTY FUEL";
    float fontSize = 20.0f;

    //pulse
    float pulse = 0.5f + 0.5f * sinf((float)GetTime() * 8.0f);
    Color textColor = Fade(RED, 0.35f + 0.65f * pulse);

    int width = GetScreenWidth();
    int textWidth = MeasureText(text, fontSize);
    float drawX = (width - textWidth) * 0.5f;
    float drawY = position.y;

    DrawText(text, (int)drawX, (int)drawY, fontSize, textColor);
}