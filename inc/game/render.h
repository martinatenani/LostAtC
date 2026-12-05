#ifndef RENDER_H
#define RENDER_H

#include "raylib.h"
///Renderer splits the atlas in sprites that can be put on the screen and associates them with an object.

/// @brief Define a sprite with ID's.
typedef enum{
    SPRITE_PLAYER = 0,
    SPRITE_COUNT //this for having the total number of sprites
}SpriteId;

/// @brief Define an object that has to be rendered.
typedef struct{
    Vector2 position;
    Vector2 size;
    float rotation;
    SpriteId spriteId;
    Color tint;
}RenderObject;

typedef struct{
    Texture2D atlas;
    Rectangle frames[SPRITE_COUNT];
}Renderer;


void renderer_init(Renderer* renderer, const char* atlasPath);
void renderer_shutdown(Renderer* renderer);
void renderer_drawObject(const Renderer* renderer, const RenderObject* obj);

#endif