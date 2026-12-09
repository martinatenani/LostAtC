#include "bullet.h"
#include "const.h"

void bullet_spawn(Bullet* bullet, Vector2 position, float speed, float damage, Renderer* renderer, SpriteId spriteId){
    if(!bullet) return;
    entity_init(&bullet->base);
    bullet->base.position = position;
    bullet->base.size = (Vector2){30.0f, 30.0f};
    bullet->base.speed = -speed;

     // Set position and size first so sprite fields start with valid dimensions
    entity_init_visuals(&bullet->base, renderer, spriteId, WHITE);
    entity_update_visuals(&bullet->base);

    bullet->damage = damage;
}

void bullet_update(Bullet* bullet, float dt){
    if(!bullet) return;
    bullet->base.position.y += bullet->base.speed*dt;
}

void bullet_draw(Bullet* bullet, Color color){
    if (!bullet) return;
    bullet->base.sprite.tint = color;
    entity_update_visuals(&bullet->base);
    entity_draw(&bullet->base);
}

bool check_out_of_bounds_bullet(Bullet* bullet){
   if (!bullet) return true;
    return(
        entity_out_bounds(&bullet->base, screenWidth, screenHeight, BOUNDS_BOTTOM) || 
        entity_out_bounds(&bullet->base, screenWidth, screenHeight, BOUNDS_TOP)
    );
}
