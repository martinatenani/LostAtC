#include "raylib.h"
#include "const.h"
#include "controls.h"
#include "entity.h"
#include "render.h"
#include "pool.h"
#include "enemy.h"
#include "player.h"
#include "bullet.h"
#include "UI.h"
#include "bg.h"
#include "island.h"
#include "refuel.h"
#include "audio.h"

#include <stdio.h>

///This contains the application

int main(int argc, char** argv){
    //Initialization----------------------------------------------
    InitWindow(screenWidth, screenHeight, "Lost At Sea");
    SetTargetFPS(60);

    Controls controls;
    controls_init(&controls);

    Renderer renderer = {0};
    renderer_init(&renderer, "assets\\1945_atlas_cleanup.png");

    Renderer rendererUI = {0};
    renderer_init(&rendererUI, "assets\\HUD.png");

    Audio audio = {0};
    audio_init(&audio);
    audio_load_sound(&audio, SOUND_SHOOT, "assets/shoot1.mp3");
    audio_load_sound(&audio, SOUND_EXPLODE, "assets/explode.wav");
    audio_load_sound(&audio, SOUND_REFUEL, "assets/up.mp3");
    audio_load_sound(&audio, SOUND_PLAYER_HIT, "assets/hit.wav");
    audio_load_music(&audio, MUSIC_GAMEPLAY, "assets/bgm.mp3", true);
    audio_play_music(&audio, MUSIC_GAMEPLAY);

    ScrollBg sea_bg = {0};
    bg_init(&sea_bg, SPRITE_SEA_BG, 64.0f, 64.0f, 90.0f); // 90 px/s downward

    StaticPool island_pool;
    pool_init(&island_pool, POOL_MAX_SLOTS, sizeof(Island));

    Player player;
    player_spawn(&player, (Vector2){screenWidth*0.5, screenHeight*0.5}, 3, &renderer, SPRITE_PLAYER_0);

    //Bullets
    StaticPool bullet_pool;
    pool_init(&bullet_pool, POOL_MAX_SLOTS, sizeof(Bullet));

    //Enemies
    StaticPool enemy_pool;
    pool_init(&enemy_pool, POOL_MAX_SLOTS, sizeof(Enemy));

    //Refueling beads
    Refuel refuel = {0};
    refuel.refuel_spawn_timer = 0.0f;
    refuel.refuel_spawn_interval = 6.0f;

    //UI
    Hud hud;
    ui_init(&hud, &rendererUI, &player, SPRITE_HUD, 12, 20);


    //Timers
    float spawn_timer = 0.0f;
    float spawn_interval = 0.8f;
    float island_spawn_timer = 0.0f;
    float island_spawn_interval = 3.0f;

    //Fixed_timestep
    const float fixed_dt = 1.0f/60.0f;
    const float max_frame_dt = 0.25f;
    float accumulator = 0.0f;
    //---------------------------------------------------------

    //GAME LOOP
    while(!WindowShouldClose()){
    //Update --------------------------------------------------
        //Calculate fixed update
        float frame_dt = GetFrameTime();
        if(frame_dt > max_frame_dt){
            frame_dt = max_frame_dt;
        }
        accumulator += frame_dt;

        audio_update(&audio);

        //FIXED-UPDATE THINGS
        while(accumulator >= fixed_dt){

            //float dt = GetFrameTime();
            controls_poll(&controls);

            bg_update(&sea_bg, fixed_dt);

            //spawning islands
            island_spawn_timer += fixed_dt;
            if (island_spawn_timer >= island_spawn_interval) {
                island_spawn_timer -= island_spawn_interval;

                size_t island_index = 0;
                Island* island = (Island*)pool_acquire(&island_pool, &island_index);
                if (island != NULL) {
                    float margin = 48.0f;
                    float x = (float)GetRandomValue((int)margin, screenWidth - (int)margin);
                    SpriteId id = (GetRandomValue(0, 1) == 0) ? SPRITE_ISLAND_1 : SPRITE_ISLAND_2;

                    island_spawn(island, (Vector2){ x, -40.0f }, sea_bg.scroll_speed, &renderer, id);
                }
            }

            //updating the islands immediately
            for (size_t i = 0; i < island_pool.capacity; ++i) {
                Island* island = (Island*)pool_get(&island_pool, i);
                if (island == NULL) continue;

                island_update(island, fixed_dt, screenHeight, &island_pool, i);
            }

            //updating the player
            player_update(&player, &controls, fixed_dt);

            //spawn enemies on a timer
            spawn_timer += fixed_dt;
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
                    float hp = 1.0f;

                    enemy_spawn(enemy, (Vector2){ x, -16.0f }, speed, hp, &renderer, SPRITE_ENEMY);
                }
            }

            //Shoot bullets
            if(player_can_shoot(&player, &controls)){
                size_t bullet_index_pool = 0;
                Bullet* bullet = (Bullet*) pool_acquire(&bullet_pool, &bullet_index_pool);
                if(bullet!=NULL){
                    float speed = 300.0f;
                    float dmg = 1.0f;
                    bullet_spawn(bullet, player_muzzle_pos(&player), speed, dmg, &renderer, SPRITE_BULLET);
                    player_on_shoot(&player,&audio);
                }
            }

            //Update active bullets + check for collisions
            for (size_t bullet_i = 0; bullet_i < bullet_pool.capacity; ++bullet_i) {
                Bullet* bullet = (Bullet*)pool_get(&bullet_pool, bullet_i);
                if (bullet == NULL) continue;

                bullet_update(bullet, fixed_dt);

                if (bullet->isExploding) {
                    if (bullet->animator.finished) {
                        pool_release(&bullet_pool, bullet_i);
                    }
                    continue;
                }

                //check for OOB
                if (check_out_of_bounds_bullet(bullet)) {
                    pool_release(&bullet_pool, bullet_i);
                    continue;
                }

                if (bullet->from_enemy) {
                    if (player.isAlive && entity_collides(&bullet->base, &player.base)) {
                       if (!player_is_invulnerable(&player)) {
                            player_take_dmg(&player, bullet->damage);
                        }
                        bullet_start_explosion(bullet);
                    }
                    continue;
                }

                //check player bullet against enemy bullets
                bool destroyed = false;
                for (size_t other_i = 0; other_i < bullet_pool.capacity; ++other_i) {
                    if (other_i == bullet_i) continue;

                    Bullet* other = (Bullet*)pool_get(&bullet_pool, other_i);
                    if (other == NULL || !other->from_enemy || other->isExploding) continue;

                    if (entity_collides(&bullet->base, &other->base)) {
                        //animation
                        bullet_start_explosion(other);
                        bullet_start_explosion(bullet);
                        destroyed = true;
                        break;
                    }
                }
                if (destroyed) continue;

                //check player bullet against enemies
                for (size_t enemy_i = 0; enemy_i < enemy_pool.capacity; ++enemy_i) {
                    Enemy* enemy = (Enemy*)pool_get(&enemy_pool, enemy_i);
                    if (enemy == NULL) continue;

                    if (entity_collides(&bullet->base, &enemy->base)) {
                        //animation
                        enemy->hp -= bullet->damage;
                        player.score += enemy->value;
                        bullet_start_explosion(bullet);
                        destroyed = true;
                        break;
                    }
                }
                if (destroyed) continue;
            }

            //Update the enemies that are active in the pool (be them active or deactivate them)
            for (size_t enemy_i = 0; enemy_i < enemy_pool.capacity; ++enemy_i) {
                Enemy* enemy = (Enemy*)pool_get(&enemy_pool, enemy_i);
                if (enemy == NULL) continue;

                enemy_update(enemy, fixed_dt);

                //shoot bullets as enemy
                enemy->shoot_timer += fixed_dt;
                if (player.isAlive &&
                    enemy->base.position.y > 0.0f &&
                    enemy->base.position.y < screenHeight - 20.0f &&
                    enemy->shoot_timer >= enemy->shoot_interval) {
                    enemy->shoot_timer = 0.0f;

                    size_t bullet_index_pool = 0;
                    Bullet* enemy_bullet = (Bullet*)pool_acquire(&bullet_pool, &bullet_index_pool);
                    if (enemy_bullet != NULL) {
                        Vector2 muzzle = { enemy->base.position.x, enemy->base.position.y + 12.0f };
                        bullet_spawn(enemy_bullet, muzzle, -300.0f, 1.0f, &renderer, SPRITE_BULLET);
                        enemy_bullet->from_enemy = true;
                    }
                }

                if (enemy->hp <= 0.0f || check_out_of_bounds_enemy(enemy)) {
                    pool_release(&enemy_pool, enemy_i);
                    continue;
                }
            }

            //Occasionally spawn a refueling bead
            if (!refuel.active) {
                refuel.refuel_spawn_timer += fixed_dt;
                if ( refuel.refuel_spawn_timer >= refuel.refuel_spawn_interval) {
                    refuel.refuel_spawn_timer = 0.0f;

                    float margin = 32.0f;
                    float x = (float)GetRandomValue((int)margin, screenWidth - (int)margin);
                    refuel_spawn(&refuel, (Vector2){ x, -20.0f }, sea_bg.scroll_speed, 25.0f, &renderer, SPRITE_BULLET);
                }
            } else {
                refuel_update(&refuel, fixed_dt);

                if (check_out_of_bounds_refuel(&refuel)) {
                    refuel.active = false;
                } else if (player.isAlive && entity_collides(&refuel.base, &player.base)) {
                    player_add_fuel(&player, refuel.value);
                    refuel.active = false;
                }
            }//refuel bead spawn
        
            accumulator -= fixed_dt;
        } //FIXED UPDATE
        //Update the UI stats
        ui_update(&hud, player.score, player.lives);
    //---------------------------------------------------------

    //Draw -------------------------------------------------------
        BeginDrawing();
        ClearBackground(BLACK);

        //Draw the bg (sea)
        bg_draw(&sea_bg, &renderer, screenWidth, screenHeight);

        //draw the islands
        for (size_t i = 0; i < island_pool.capacity; ++i) {
            Island *island = (Island*)pool_get_const(&island_pool, i);
            if (island == NULL) continue;

            island_draw(island, &renderer);
        }

        player_draw(&player, WHITE);

        //Draw active enemies
        for (size_t i = 0; i < enemy_pool.capacity; ++i) {
            Enemy *enemy = (Enemy*)pool_get_const(&enemy_pool, i);
            if (enemy == NULL) continue;

            enemy_draw(enemy, WHITE);
        }

        //Draw active bullets
        for (size_t i = 0; i < bullet_pool.capacity; ++i) {
            Bullet *bullet = (Bullet*)pool_get_const(&bullet_pool, i);
            if (bullet == NULL) continue;

            bullet_draw(bullet, WHITE);
        }

        //Draw the refuel bead
        if (refuel.active) {
            refuel_draw(&refuel, GREEN);
        }
       
        //Draw the UI
        ui_draw(&hud, &renderer, screenWidth, screenHeight);

        
        //player is out of fuel
        if (player.isAlive && !player_has_fuel(&player)) {
            ui_empty_fuel(&hud, (Vector2){ 0.0f, 16.0f });
        }

        EndDrawing();
    //-----------------------------------------------------------
    }//WindowShouldClose

    //De-Initialization----------------------------------------------------
    pool_destroy(&enemy_pool);
    pool_destroy(&bullet_pool);
    pool_destroy(&island_pool);
    renderer_shutdown(&renderer);
    renderer_shutdown(&rendererUI);
    audio_shutdown(&audio);
    CloseWindow();
    //---------------------------------------------------------------------

    return 0;
}