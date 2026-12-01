#include "entity.h"
#include "const.h"

static float ClampFloat(float value, float min, float max){
    if(value<min) return min;
    if(value>max) return max;
    return value;
}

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

    entity->position.x = ClampFloat(entity->position.x, halfWidth, (float)screenWidth - halfWidth);    //entity->position.y = ClampFloat(entity->position.y, halfHeight, 600.0f - halfHeight);
    entity->position.y = ClampFloat(entity->position.y, halfHeight, (float)screenHeight - halfHeight);
}