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

    //Visuals
    Renderer* renderer;
    RenderObject sprite;
}Entity;

/// @brief Initialize an entity with default values.
/// @param entity 
void entity_init(Entity* entity);

/// @brief Initializes the visuals for this entity.
/// @param entity 
/// @param renderer 
/// @param spriteId 
/// @param tint 
void entity_init_visuals(Entity* entity, Renderer* renderer, SpriteId spriteId, Color tint);

/// @brief Update the entity's state based on the provided controls.
/// @param entity 
/// @param controls 
/// @param dt Delta time
void entity_update(Entity* entity, const Controls* controls, float dt);

/// @brief Draw this entity
/// NOTE: this couples the concept of entity with a visual representation on the screen
/// @param entity 
void entity_draw(const Entity* entity);

/// @brief Defines screen boundaries
typedef enum{
    BOUNDS_NONE     = 0,
    BOUNDS_TOP      = 1 << 0,
    BOUNDS_BOTTOM   = 1 << 1,
    BOUNDS_LEFT     = 1 << 2,
    BOUNDS_RIGHT    = 1 << 3,
    BOUNDS_ALL = BOUNDS_TOP | BOUNDS_BOTTOM | BOUNDS_LEFT | BOUNDS_RIGHT,
}BoundsMask;

/// @brief Checks if an entity is out of bounds. 
/// TODO: adapt this to account for the UI.
/// @param entity 
/// @param width 
/// @param height 
/// @param check_edges 
/// @return 
bool entity_out_bounds(const Entity* entity, int width, int height, unsigned int check_edges);

/// @brief Defines a square area to evaluate collisions.
/// @param entity 
/// @return 
Rectangle define_collision_square(const Entity* entity);

/// @brief Checks if two entities collide.
/// @param a 
/// @param b 
/// @return 
bool entity_collides(const Entity* a, const Entity* b);

/// @brief Update the visuals
/// @param entity 
void entity_update_visuals(Entity* entity);

#endif