#include "render.h"
#include <stdio.h>

void renderer_init(Renderer* renderer, const char* atlasPath){
    renderer->atlas = LoadTexture(atlasPath);

    //Define a series of frames for the renderer to recover the sprite from the atlas
    const int rows = 16;
    const int cols = 26;
    const float pad = 0.5f;
    float tex_size_W = (float)renderer->atlas.width;
    float tex_size_H = (float)renderer->atlas.height;
    /*
    renderer->frames[SPRITE_PLAYER] = atlas_cell_rect(renderer->atlas, 0, 11, 2, 2, cols, rows, pad);
    renderer->frames[SPRITE_ENEMY]  = atlas_cell_rect(renderer->atlas, 0, 3, 1, 1, cols, rows, pad);
    renderer->frames[SPRITE_BULLET] = atlas_cell_rect(renderer->atlas, 1, 5, 1, 1, cols, rows, pad);
    */

    //player animations
    renderer->frames[SPRITE_PLAYER_0] = (Rectangle){  0.0f, 395.0f, 66.0f, 66.0f };
    renderer->frames[SPRITE_PLAYER_1] = (Rectangle){  66.0f, 395.0f, 66.0f, 66.0f };
    renderer->frames[SPRITE_PLAYER_2] = (Rectangle){  132.0f, 395.0f, 66.0f, 66.0f };

    renderer->frames[SPRITE_ENEMY]  = (Rectangle){  0.0f, 100.0f, 33.0f, 33.0f };

    renderer->frames[SPRITE_BULLET] = (Rectangle){ 33.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_0] = (Rectangle){ 66.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_1] = (Rectangle){ 99.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_2] = (Rectangle){ 132.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_3] = (Rectangle){ 165.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_4] = (Rectangle){ 198.0f, 165.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_BULLET_EXPLOSION_5] = (Rectangle){ 231.0f, 165.0f, 33.0f, 33.0f };

    renderer->frames[SPRITE_REFUEL_BEAD_0] = (Rectangle){ 264.0f, 99.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_REFUEL_BEAD_1] = (Rectangle){ 264.0f, 132.0f, 33.0f, 33.0f };
    renderer->frames[SPRITE_REFUEL_BEAD_2] = (Rectangle){ 264.0f, 165.0f, 33.0f, 33.0f };

    renderer->frames[SPRITE_SEA_BG] = (Rectangle){ 265.0f, 368.0f, 25.0f, 25.0f };
    renderer->frames[SPRITE_ISLAND_1] = (Rectangle){ 99.0f, 495.0f, 66.0f, 66.0f }; //163.0f, 495.0f, 66.0f, 66.0f
    renderer->frames[SPRITE_ISLAND_2] = (Rectangle){ 163.0f, 495.0f, 66.0f, 66.0f }; //99.0f, 495.0f, 66.0f, 66.0f
    renderer->frames[SPRITE_ISLAND_3] = (Rectangle){ 229.0f, 495.0f, 66.0f, 66.0f };
    
    renderer->frames[SPRITE_HUD] = (Rectangle){ 0.0f, 0.0f, tex_size_W, tex_size_H };
    renderer->frames[SPRITE_LIVES_HUD] = (Rectangle){ 231.0f, 0.0f, 33.0f, 33.0f };

    //Add other textures here
}

void renderer_shutdown(Renderer* renderer){
    if(!renderer) return;
    UnloadTexture(renderer->atlas);
}

void renderer_drawObject(const Renderer* renderer, const RenderObject* obj){
    if(!obj || !renderer ) return;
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

static Rectangle atlas_cell_rect(Texture2D atlas, int col, int row, int span_cols, int span_rows, int cols, int rows, float pad){
    float cell_w = (float)atlas.width/(float)cols;
    float cell_h = (float)atlas.height/(float)rows;

    TraceLog(LOG_INFO, "Cropped atlas %dx%d -> cell %.2fx%.2f",
         atlas.width, atlas.height, cell_w, cell_h);

    return(Rectangle){
        .x = (float)col*cell_w + pad,
        .y = (float)row*cell_h + pad,
        .width = ((float)span_cols*cell_w) - (pad*2.0f),
        .height = ((float)span_rows*cell_h) - (pad*2.0f)
    };
}

void anim_init(Animator* anim, const AnimationClip* clip){
    if(anim==NULL) return;
    anim->clip = clip;
    anim->timer = 0.0f;
    anim->currentFrame = 0;
    anim->finished = false;
}

void anim_set_clip(Animator* anim, const AnimationClip* clip, bool resetIfSame){
    if(anim == NULL) return;
    if(!resetIfSame && anim->clip == clip) return;
    anim_init(anim,clip);
}

void anim_update(Animator* anim, float dt){
    if(
        anim == NULL || 
        anim->clip == NULL || 
        anim->clip->frameCount <= 1 || 
        anim->finished) return;

    anim->timer += dt;
    while(anim->timer >= anim->clip->frameDuration){
        anim->timer -= anim->clip->frameDuration;
        anim->currentFrame++;

        if(anim->currentFrame >= anim->clip->frameCount){
            if(anim->clip->loop){
                anim->currentFrame = 0;
            }else{
                anim->currentFrame = anim->clip->frameCount - 1;
                anim->finished = true;
                break;
            }
        }
    }
}

SpriteId anim_current_sprite(const Animator* anim, SpriteId fallback){
if (
    anim == NULL || 
    anim->clip == NULL || 
    anim->clip->frameCount <= 0) return fallback;

    return anim->clip->frames[anim->currentFrame];
}
