#include "raylib.h"
#include "const.h"
#include "controls.h"
#include "entity.h"
#include "render.h"
#include "pool.h"
#include "enemy.h"
#include "bullet.h"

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
    float fire_interval = 0.03f; //TODO: move this inside the player 
    float fire_cd = 0.0f;

    //Bullets
    StaticPool bullet_pool;
    pool_init(&bullet_pool, POOL_MAX_SLOTS, sizeof(Bullet));

    //Enemies
    StaticPool enemy_pool;
    pool_init(&enemy_pool, POOL_MAX_SLOTS, sizeof(Enemy));

    //Timer
    float spawn_timer = 0.0f;
    float spawn_interval = 0.8f;
    //---------------------------------------------------------

    while(!WindowShouldClose()){
    //Update --------------------------------------------------
        float dt = GetFrameTime();
        controls_poll(&controls);
        entity_update(&player, &controls, dt);

        //spawn enemies on a timer
        spawn_timer += dt;
        if(spawn_timer >= spawn_interval){
            spawn_timer -= spawn_interval;

            size_t enemy_index_pool = 0;
            Enemy* enemy = (Enemy*) pool_acquire(&enemy_pool, &enemy_index_pool);
            if(enemy!=NULL){
                //get a random position
                float margin = 24.0f;
                float x = (float)GetRandomValue((int)margin, screenWidth - (int)margin);
                //set some random values for the enemy
                float speed = (float)GetRandomValue(110, 220);
                float hp = 2.0f;

                enemy_spawn(enemy, (Vector2){ x, -16.0f }, speed, hp);
            }
        }

        //Update the enemies that are active in the pool (be them active or deactivate them)
        for(size_t i = 0; i < enemy_pool.capacity; ++i){
            Enemy* enemy = (Enemy*)pool_get(&enemy_pool, i);
            if(enemy == NULL) continue;

            enemy_update(enemy,dt);

            if(enemy->hp <= 0.0f || check_out_of_bounds_enemy(enemy)){
                pool_release(&enemy_pool, i);
            }
        }


        //Spawn bullets when receiving input but add a cd
        fire_cd -= dt;
        if(fire_cd<0.0f){
            fire_cd = 0.0f;
        }

        if(controls.shootPressed && fire_cd <= 0.0f){
            size_t bullet_index_pool = 0;
            Bullet* bullet = (Bullet*) pool_acquire(&bullet_pool, &bullet_index_pool);
            if(bullet!=NULL){
                //player shoot position
                Vector2 spawn_position={
                    player.position.x,
                    player.position.y - player.size.y * 0.5f-8.0f,
                };
                //set some random values for the bullet
                float speed = 300.0f;
                float dmg = 1.0f;

                bullet_spawn(bullet, spawn_position, speed, dmg);
                fire_cd = fire_interval;
            }
        }

        //Update the bullets that are active in the pool
        for(size_t i = 0; i < bullet_pool.capacity; ++i){
            Bullet* bullet = (Bullet*)pool_get(&bullet_pool, i);
            if(bullet == NULL) continue;

            bullet_update(bullet,dt);

            if(check_out_of_bounds_bullet(bullet)){
                pool_release(&bullet_pool, i);
            }
        }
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

        //Draw active enemies
        for (size_t i = 0; i < enemy_pool.capacity; ++i) {
            const Enemy *enemy = (const Enemy *)pool_get_const(&enemy_pool, i);
            if (enemy == NULL) continue;

            enemy_draw(enemy, BLUE);
        }

        //Draw active bullets
        for (size_t i = 0; i < bullet_pool.capacity; ++i) {
            const Bullet *bullet = (const Bullet *)pool_get_const(&bullet_pool, i);
            if (bullet == NULL) continue;

            bullet_draw(bullet, GREEN);
        }
    //this for printing the sprites
    //renderer_drawObject(&renderer, &player);
    
    //DrawText("You are lost at sea.", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    //-----------------------------------------------------------
    }//WindowShouldClose

    //De-Initialization----------------------------------------------------
    pool_destroy(&enemy_pool);
    pool_destroy(&bullet_pool);
    renderer_shutdown(&renderer);
    CloseWindow();
    //---------------------------------------------------------------------

    return 0;
}