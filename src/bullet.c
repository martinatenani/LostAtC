#include "bullet.h"
#include "const.h"

void bullet_spawn(Bullet* bullet, Vector2 position, float speed, float damage, Renderer* renderer, SpriteId spriteId){
    if(!bullet) return;
    entity_init(&bullet->base);
    bullet->base.position = position;
    bullet->base.size = (Vector2){30.0f, 30.0f};
    bullet->base.speed = -speed;
    bullet->isExploding = false;

     // Set position and size first so sprite fields start with valid dimensions
    entity_init_visuals(&bullet->base, renderer, spriteId, WHITE);

    anim_init(&bullet->animator, &BULLET_FLY_CLIP);
    bullet->base.sprite.spriteId = anim_current_sprite(&bullet->animator, spriteId);

    entity_update_visuals(&bullet->base);

    bullet->damage = damage;
}

void bullet_update(Bullet* bullet, float dt){
    if(!bullet) return;

    if(bullet->isExploding){
        anim_update(&bullet->animator, dt);
        bullet->base.sprite.spriteId = anim_current_sprite(&bullet->animator, bullet->base.sprite.spriteId);
        return;
    }

    bullet->base.position.y += bullet->base.speed*dt;
    anim_update(&bullet->animator, dt);
    bullet->base.sprite.spriteId = anim_current_sprite(&bullet->animator, bullet->base.sprite.spriteId);
}

void bullet_start_explosion(Bullet* bullet){
    if(!bullet || bullet->isExploding) return;
    bullet->isExploding = true;
    anim_set_clip(&bullet->animator, &BULLET_EXPLOSION_CLIP, true);
}

void bullet_draw(Bullet* bullet, Color color){
    if (!bullet) return;
    bullet->base.sprite.spriteId = anim_current_sprite(&bullet->animator, bullet->base.sprite.spriteId);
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
