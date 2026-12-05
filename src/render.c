#include "render.h"

/// @brief Initialize the renderer with an atlas.
/// @param renderer 
/// @param atlasPath 
void renderer_init(Renderer* renderer, const char* atlasPath){
    renderer->atlas = LoadTexture(atlasPath);

    //Define a series of frames for the renderer to recover the sprite from the atlas
    renderer->frames[SPRITE_PLAYER] = (Rectangle){0.0f, 0.0f, 32.0f, 32.0f};
    //Add other textures here
}

void renderer_shutdown(Renderer* renderer){
    UnloadTexture(renderer->atlas);
}

void renderer_drawObject(const Renderer* renderer, const RenderObject* obj){
    if(obj->spriteId < 0 || obj->spriteId >= SPRITE_COUNT ) return;
    
    Rectangle source = renderer->frames[obj->spriteId];
    Rectangle destination = {
        obj->position.x,
        obj->position.y,
        obj->size.x,
        obj->size.y
    };
    Vector2 origin = {
        obj->size.x * 0.5f,
        obj->size.y * 0.5f,
    };

    DrawTexturePro(renderer->atlas, source, destination, origin, obj->rotation, obj->tint);
}
