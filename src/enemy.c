#include "enemy.h"
#include "const.h"

void enemy_spawn(Enemy* enemy, Vector2 position, float speed, float hp){
    if(!enemy) return;
    entity_init(&enemy->base);
    enemy->base.position = position;
    enemy->base.size = (Vector2){32.0f, 32.0f};
    enemy->base.speed = speed;
    enemy->hp = hp;
}

void enemy_update(Enemy* enemy, float dt){
    if(!enemy) return;
    enemy->base.position.y += enemy->base.speed*dt;
}

void enemy_draw(const Enemy* enemy, Color color){
    if (!enemy) return;
    Rectangle square = {
        enemy->base.position.x - enemy->base.size.x * 0.5f,
        enemy->base.position.y - enemy->base.size.y * 0.5f,
        enemy->base.size.x,
        enemy->base.size.y
    };
    DrawRectangleRec(square, color);
}

bool check_out_of_bounds_enemy(Enemy* enemy){
    if (!enemy) return true;

    float top_edge = enemy->base.position.y - enemy->base.size.y * 0.5f;
    return top_edge > (float)screenHeight;
}