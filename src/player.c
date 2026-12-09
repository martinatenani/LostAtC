#include "player.h"
#include "const.h"
#include <stdio.h>

void player_spawn(Player* player, Vector2 position, size_t lives, Renderer* renderer, SpriteId spriteId) {
    if (!player) return;

    entity_init(&player->base);
    player->base.position = position;
    player->base.size = (Vector2){70.0f, 70.0f};
    player->base.speed = 100.0f;

    // Set position and size first so sprite fields start with valid dimensions
    entity_init_visuals(&player->base, renderer, spriteId, WHITE);
    
    anim_init(&player->animator, &PLAYER_IDLE_CLIP);
    player->base.sprite.spriteId = anim_current_sprite(&player->animator, spriteId);

    entity_update_visuals(&player->base);

    player->fire_interval = 0.03f;
    player->fire_cd = 0.0f;
    player->lives = lives;
    player->score = 0;
    player->max_fuel = 100.0f;
    player->current_fuel = player->max_fuel;
    player->fuel_burn_rate = 5.0f;

    player->isAlive = true;
}

void player_update(Player* player, Controls* controls, float dt) {
    if (!player) return;
    if(!player->isAlive) return; //do not update the player if we are dead

    if (player->fire_cd > 0.0f) {
        player->fire_cd -= dt;
        if (player->fire_cd < 0.0f) {
            player->fire_cd = 0.0f;
        }
    }

    if (controls) {
        entity_update(&player->base, controls, dt);
    }

    anim_update(&player->animator, dt);

    // Keep sprite transform synced with entity base
    player->base.sprite.position = player->base.position;
    player->base.sprite.size = player->base.size;
    player->base.sprite.rotation = player->base.rotation;
    player->base.sprite.spriteId = anim_current_sprite(&player->animator, player->base.sprite.spriteId);

    //fuel update
    printf("Fuel is: %.1f\n", player->current_fuel);
    if (player->current_fuel > 0.0f) {
        player->current_fuel -= player->fuel_burn_rate * dt;
        if (player->current_fuel < 0.0f) {
            player->current_fuel = 0.0f;
        }
    }
}

void player_draw(Player* player, Color color) {
    if (!player) return;
    player->base.sprite.spriteId = anim_current_sprite(&player->animator, player->base.sprite.spriteId);
    player->base.sprite.tint = color;
    entity_update_visuals(&player->base);
    entity_draw(&player->base);
}

bool player_can_shoot(const Player *player, const Controls *controls){
    if (!player || !controls) return false;
    if(!player->isAlive) return false;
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
