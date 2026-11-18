#include "raylib.h"

int main(int argc, char** argv){
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Lost At Sea");
    SetTargetFPS(60);

    while(!WindowShouldClose()){
        //Update
        //Variables
        //Draw

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("You are lost at sea.", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    return 0;
}