#include "player.h"
#include "const.h"

void player_spawn(Player* player, Vector2 position, size_t lives){
    if(!player) return;
    entity_init(&player->base);
    player->base.position = position;
    player->base.size = (Vector2){48.0f, 48.0f};
    player->base.speed = 100.0f;
    player->fire_interval = 0.03f; //TODO: move this inside the player 
    player->fire_cd = 0;
    player->lives = lives;
    player->score = 0;
}

void player_update(Player* player, Controls* controls, float dt){
    if (!player) return;
    if (player->fire_cd > 0.0f) {
        player->fire_cd -= dt;
        if (player->fire_cd < 0.0f) {
            player->fire_cd = 0.0f;
        }
    }

    if (controls) {
        player->base.position.x += controls->movement.x * player->base.speed * dt;
        player->base.position.y += controls->movement.y * player->base.speed * dt;
    }

    float half_w = player->base.size.x * 0.5f;
    float half_h = player->base.size.y * 0.5f;

    player->base.position.x = ClampFloat(player->base.position.x, half_w, (float)screenWidth - half_w);
    player->base.position.y = ClampFloat(player->base.position.y, half_h, (float)screenHeight - half_h);
}

void player_draw(const Player* player, Color color){
    if (!player) return;
    Rectangle rect = {
        player->base.position.x - player->base.size.x * 0.5f,
        player->base.position.y - player->base.size.y * 0.5f,
        player->base.size.x,
        player->base.size.y
    };
    DrawRectangleRec(rect, color);
}

bool player_can_shoot(const Player *player, const Controls *controls){
    if (!player || !controls) return false;
    return controls->shootPressed && player->fire_cd <= 0.0f;
}

void player_on_shoot(Player *player){
    if (!player) return;
    player->fire_cd = player->fire_interval;
}

Vector2 player_muzzle_pos(const Player *player){
    if (!player) return (Vector2){0.0f, 0.0f};
    return (Vector2){
        player->base.position.x,
        player->base.position.y - player->base.size.y * 0.5f - 8.0f
    };
}