#include "bullet.h"
#include "const.h"

void bullet_spawn(Bullet* bullet, Vector2 position, float speed, float damage){
    if(!bullet) return;
    entity_init(&bullet->base);
    bullet->base.position = position;
    bullet->base.size = (Vector2){10.0f, 10.0f};
    bullet->base.speed = -speed;
    bullet->damage = damage;
}

void bullet_update(Bullet* bullet, float dt){
    if(!bullet) return;
    bullet->base.position.y += bullet->base.speed*dt;
}

void bullet_draw(const Bullet* bullet, Color color){
    if (!bullet) return;
    Rectangle square = {
        bullet->base.position.x - bullet->base.size.x * 0.5f,
        bullet->base.position.y - bullet->base.size.y * 0.5f,
        bullet->base.size.x,
        bullet->base.size.y
    };
    DrawRectangleRec(square, color);
}

bool check_out_of_bounds_bullet(Bullet* bullet){
   if (!bullet) return true;
    float bottom_edge = bullet->base.position.y + bullet->base.size.y * 0.5f;
    return bottom_edge < 0.0f;
}
