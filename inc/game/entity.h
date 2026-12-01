#ifndef ENTITY_H
#define ENTITY_H
#include "raylib.h"
#include "controls.h"
#include "render.h"

/// @brief Defines a thing that can be drawn on the screen.
typedef struct entity{
    Vector2 position;
    Vector2 size;
    float rotation;
    float speed;
    SpriteId sprite;
    Color tint; //to overlay a color on the sprite
}Entity;

/// @brief Clamp a float.
/// @param value 
/// @param min 
/// @param max 
/// @return 
static float ClampFloat(float value, float min, float max);

/// @brief Initialize an entity with default values.
/// @param entity 
void entity_init(Entity* entity);

/// @brief Update the entity's state based on the provided controls.
/// @param entity 
/// @param controls 
/// @param dt Delta time
void entity_update(Entity* entity, const Controls* controls, float dt);

#endif