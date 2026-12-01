#include "raylib.h"
#include "const.h"
#include "controls.h"
#include "entity.h"
#include "render.h"

///This contains the application

int main(int argc, char** argv){
    //Initialization----------------------------------------------
    InitWindow(screenWidth, screenHeight, "Lost At Sea");
    SetTargetFPS(60);

    Controls controls;
    controls_init(&controls);

    Renderer renderer = {0};
    renderer_init(&renderer, "assets\\1945_atlas.png");

    Entity player;
    entity_init(&player);
    player.position = (Vector2){200.0f, 200.0f};
    player.size = (Vector2){48.0f, 48.0f};
    player.speed = 100.0f;
    //---------------------------------------------------------

    while(!WindowShouldClose()){
    //Update --------------------------------------------------
        float dt = GetFrameTime();
        controls_poll(&controls);
        entity_update(&player, &controls, dt);
    //---------------------------------------------------------

    //Draw -------------------------------------------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        //tmp draw a rectangle
        Rectangle rect ={
            player.position.x - player.size.x*0.5f,
            player.position.y - player.size.y*0.5f,
            player.size.x,
            player.size.y
        };
        DrawRectangleRec(rect, RED);

    //this for printing the sprites
    //renderer_drawObject(&renderer, &player);
    
    //DrawText("You are lost at sea.", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    //-----------------------------------------------------------
    }//WindowShouldClose

    //De-Initialization----------------------------------------------------
    renderer_shutdown(&renderer);
    CloseWindow();
    //---------------------------------------------------------------------

    return 0;
}