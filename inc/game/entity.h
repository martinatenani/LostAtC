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

/// @brief Initialize an entity with default values.
/// @param entity 
void entity_init(Entity* entity);

/// @brief Update the entity's state based on the provided controls.
/// @param entity 
/// @param controls 
/// @param dt Delta time
void entity_update(Entity* entity, const Controls* controls, float dt);

/// @brief Defines screen boundaries
typedef enum{
    BOUNDS_NONE     = 0,
    BOUNDS_TOP      = 1 << 0,
    BOUNDS_BOTTOM   = 1 << 1,
    BOUNDS_LEFT     = 1 << 2,
    BOUNDS_RIGHT    = 1 << 3,
    BOUNDS_ALL = BOUNDS_TOP | BOUNDS_BOTTOM | BOUNDS_LEFT | BOUNDS_RIGHT,
}BoundsMask;

bool entity_out_bounds(const Entity* entity, int width, int height, unsigned int check_edges);

Rectangle define_collision_square(const Entity* entity);
bool entity_collides(const Entity* a, const Entity* b);

#endif