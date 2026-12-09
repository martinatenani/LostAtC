#include "enemy.h"
#include "const.h"

void enemy_spawn(Enemy* enemy, Vector2 position, float speed, float hp, Renderer* renderer, SpriteId spriteId){
    if(!enemy) return;
    entity_init(&enemy->base);
    enemy->base.position = position;
    enemy->base.size = (Vector2){32.0f, 32.0f};
    enemy->base.speed = speed;

    // Set position and size first so sprite fields start with valid dimensions
    entity_init_visuals(&enemy->base, renderer, spriteId, WHITE);

    anim_init(&enemy->animator, &ENEMY_FLY_CLIP);
    enemy->base.sprite.spriteId = anim_current_sprite(&enemy->animator, spriteId);

    entity_update_visuals(&enemy->base);

    enemy->hp = hp;
    enemy->value = 10;
    enemy->shoot_interval = 0.3f;
    enemy->shoot_timer = 0.0f;
}

void enemy_update(Enemy* enemy, float dt){
    if(!enemy) return;
    enemy->base.position.y += enemy->base.speed*dt;
    anim_update(&enemy->animator, dt);
}

void enemy_draw(Enemy* enemy, Color color){
    if (!enemy) return;
    enemy->base.sprite.spriteId = anim_current_sprite(&enemy->animator, enemy->base.sprite.spriteId);
    enemy->base.sprite.tint = color;
    entity_update_visuals(&enemy->base);
    entity_draw(&enemy->base);
}

bool check_out_of_bounds_enemy(Enemy* enemy){
    if (!enemy) return true;
    return(entity_out_bounds(&enemy->base, screenWidth, screenHeight, BOUNDS_BOTTOM));
}