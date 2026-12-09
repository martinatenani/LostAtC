#include "refuel.h"
#include "const.h"

static const SpriteId REFUEL_IDLE_FRAMES[] = {
    SPRITE_REFUEL_BEAD_0,
    SPRITE_REFUEL_BEAD_1,
    SPRITE_REFUEL_BEAD_2,
};

static const AnimationClip REFUEL_IDLE_CLIP = {
    .frames = REFUEL_IDLE_FRAMES,
    .frameCount = sizeof(REFUEL_IDLE_FRAMES) / sizeof(REFUEL_IDLE_FRAMES[0]),
    .frameDuration = 0.12f,
    .loop = true
};

void refuel_spawn(Refuel* refuel, Vector2 position, float speed, float value, Renderer* renderer, SpriteId spriteId) {
    if (!refuel) return;

    entity_init(&refuel->base);
    refuel->base.position = position;
    refuel->base.size = (Vector2){60.0f, 60.0f};
    refuel->base.speed = speed;

    refuel->value = value;
    refuel->active = true;

    entity_init_visuals(&refuel->base, renderer, spriteId, WHITE);

    anim_init(&refuel->animator, &REFUEL_IDLE_CLIP);
    refuel->base.sprite.spriteId = anim_current_sprite(&refuel->animator, spriteId);

    entity_update_visuals(&refuel->base);
}

void refuel_update(Refuel* refuel, float dt) {
    if (!refuel) return;

    refuel->base.position.y += refuel->base.speed * dt;

    anim_update(&refuel->animator, dt);
    refuel->base.sprite.spriteId = anim_current_sprite(&refuel->animator, refuel->base.sprite.spriteId);
}

void refuel_draw(Refuel* refuel, Color color) {
    if (!refuel) return;

    refuel->base.sprite.spriteId = anim_current_sprite(&refuel->animator, refuel->base.sprite.spriteId);
    refuel->base.sprite.tint = color;
    entity_update_visuals(&refuel->base);
    entity_draw(&refuel->base);
}

void add_fuel_player(){

}

bool check_out_of_bounds_refuel(Refuel* refuel) {
    if (!refuel) return true;
    return entity_out_bounds(&refuel->base, screenWidth, screenHeight, BOUNDS_BOTTOM);
}