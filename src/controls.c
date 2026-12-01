#include "controls.h"
#include <math.h>

const float square_float(float n){
    return n*n;
}

void controls_init(Controls* controls){
    *controls = (Controls){
        .movement = {0.0f, 0.0f},
        .shootPressed = false,
    };
}

void controls_poll(Controls* controls){
    *controls = (Controls){
        .movement = {0.0f, 0.0f},
        .shootPressed = false,
    };

    //Poll for button presses during this frame
    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) controls->movement.x += 1.0f;
    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) controls->movement.x -= 1.0f;
    if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) controls->movement.y += 1.0f;
    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) controls->movement.y -= 1.0f;

    //Normalize diagonal movement
    float length = sqrtf(square_float(controls->movement.x) + square_float(controls->movement.y));
    if(length>1.0f){
        controls->movement.x /= length;
        controls->movement.y /= length;
    }
    controls->shootPressed = IsKeyPressed(KEY_SPACE);
}