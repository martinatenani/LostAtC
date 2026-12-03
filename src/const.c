#include "const.h"
int screenWidth = 640;
int screenHeight = 480;

float ClampFloat(float value, float min, float max){
    if(value<min) return min;
    if(value>max) return max;
    return value;
}
