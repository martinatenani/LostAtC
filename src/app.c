#include "raylib.h"
#include "render.h"

///This contains the application

int main(int argc, char** argv){
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Lost At Sea");
    SetTargetFPS(60);

    Renderer renderer = {0};
    renderer_init(&renderer, "assets\\1945_atlas.png");

    RenderObject player = {
        .position = {200.0f, 200.0f},
        .size = {60.0f, 60.0f},
        .sprite = SPRITE_PLAYER,
        .rotation = 0.0f,
        .tint = WHITE
    };

    while(!WindowShouldClose()){
        //Update
        //Variables
        //Draw

        BeginDrawing();
        ClearBackground(RAYWHITE);

        //this for printing the sprites
        //renderer_drawObject(&renderer, &player);
        
        //DrawText("You are lost at sea.", 190, 200, 20, LIGHTGRAY);
        
        EndDrawing();
    }

    renderer_shutdown(&renderer);
    CloseWindow();
    return 0;
}