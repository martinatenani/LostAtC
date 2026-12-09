#ifndef RENDER_H
#define RENDER_H

#include "raylib.h"
#include "const.h"
///Renderer splits the atlas in sprites that can be put on the screen and associates them with an object.

/// @brief Define a sprite with ID's.
typedef enum{
    //player animations
    SPRITE_PLAYER_0,
    SPRITE_PLAYER_1,
    SPRITE_PLAYER_2,

    SPRITE_ENEMY,

    SPRITE_BULLET,
    SPRITE_BULLET_EXPLOSION_0,
    SPRITE_BULLET_EXPLOSION_1,
    SPRITE_BULLET_EXPLOSION_2,
    SPRITE_BULLET_EXPLOSION_3,
    SPRITE_BULLET_EXPLOSION_4,
    SPRITE_BULLET_EXPLOSION_5,

    SPRITE_REFUEL_BEAD_0,
    SPRITE_REFUEL_BEAD_1,
    SPRITE_REFUEL_BEAD_2,

    SPRITE_SEA_BG,
    SPRITE_HUD,
    SPRITE_LIVES_HUD,
    SPRITE_ISLAND_1,
    SPRITE_ISLAND_2,
    SPRITE_ISLAND_3,
    SPRITE_COUNT, //this for having the total number of sprites
}SpriteId;

typedef struct{
    const SpriteId* frames;
    int frameCount;
    float frameDuration;
    bool loop;
}AnimationClip;

typedef struct{
    const AnimationClip* clip;
    float timer;
    int currentFrame;
    bool finished;
}Animator;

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

/// @brief Init the renderer
/// @param renderer 
/// @param atlasPath 
void renderer_init(Renderer* renderer, const char* atlasPath);
/// @brief Clear the renderer
/// @param renderer 
void renderer_shutdown(Renderer* renderer);
/// @brief Render an object on screen
/// @param renderer 
/// @param obj 
void renderer_drawObject(const Renderer* renderer, const RenderObject* obj);
/// @brief Support function to return a rectangle of a sprite.
/// @param atlas 
/// @param col 
/// @param row 
/// @param cols 
/// @param rows 
/// @param pad 
/// @return 

void anim_init(Animator* anim, const AnimationClip* clip);
void anim_set_clip(Animator* anim, const AnimationClip* clip, bool resetIfSame);
void anim_update(Animator* anim, float dt);
SpriteId anim_current_sprite(const Animator* anim, SpriteId fallback);

/// @brief Support function to return a rectangle of a sprite.
/// @param atlas 
/// @param col 
/// @param row 
/// @param span_cols 
/// @param span_rows 
/// @param cols 
/// @param rows 
/// @param pad 
/// @return 
static Rectangle atlas_cell_rect(Texture2D atlas, int col, int row, int span_cols, int span_rows, int cols, int rows, float pad);
#endif