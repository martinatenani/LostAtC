#include "const.h"
int screenWidth = 800;
int screenHeight = 450;

float ClampFloat(float value, float min, float max){
    if(value<min) return min;
    if(value>max) return max;
    return value;
}
