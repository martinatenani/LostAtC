#include "entity.h"
#include "const.h"

void entity_init(Entity* entity){
    entity->position = (Vector2){0.0f, 0.0f};
    entity->size = (Vector2){0.0f, 0.0f};
    entity->rotation = 0.0f;
    entity->speed = 1.0f;
    entity->sprite = SPRITE_PLAYER;
    entity->tint = WHITE;
}

void entity_update(Entity* entity, const Controls* controls, float dt){
    entity->position.x += controls->movement.x * entity->speed * dt;
    entity->position.y += controls->movement.y * entity->speed * dt;

    float halfWidth = entity->size.x *  0.5f;
    float halfHeight = entity->size.y * 0.5f;

    entity->position.x = ClampFloat(entity->position.x, halfWidth, (float)screenWidth - halfWidth);    
    entity->position.y = ClampFloat(entity->position.y, halfHeight, (float)screenHeight - halfHeight);
}

bool entity_out_bounds(const Entity* entity, int width, int height, unsigned int check_edges){
    if(!entity) return true;

    float half_w = entity->size.x * 0.5f;
    float half_h = entity->size.y * 0.5f;

    if((check_edges & BOUNDS_TOP) && (entity->position.y + half_h) < 0.0f) return true;
    if((check_edges & BOUNDS_BOTTOM) && (entity->position.y - half_h) > (float)height) return true;
    if((check_edges & BOUNDS_LEFT) && (entity->position.x + half_w) < 0.0f) return true;
    if((check_edges & BOUNDS_RIGHT) && (entity->position.x + half_w) > (float)width) return true;

    return false;
}

Rectangle define_collision_square(const Entity* entity){
    return(Rectangle){
        entity->position.x - entity->size.x * 0.5f,
        entity->position.y - entity->size.y * 0.5f,
        entity->size.x,
        entity->size.y
    };
}

bool entity_collides(const Entity* a, const Entity* b){
    if(!a || !b) return false;
    return CheckCollisionRecs(define_collision_square(a), define_collision_square(b));
}