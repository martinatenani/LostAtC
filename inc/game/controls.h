#ifndef CONTROLS_H
#define CONTROLS_H
#include "raylib.h"
#include <stdbool.h>

typedef struct controls{
    Vector2 movement;
    bool shootPressed;
}Controls;

/// @brief Square of a number.
/// @param n 
/// @return 
const float square_float(float n);

/// @brief Initializes the controls.
/// @param controls 
void controls_init(Controls* controls);

/// @brief Polls the controls to check for input.
/// @param controls 
void controls_poll(Controls* controls);
#endif