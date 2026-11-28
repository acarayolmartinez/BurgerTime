#include "game.h"

static Player player;
static uint8_t move_delay;

void player_init(void)
{
    player.x = PLAYER_START_X;
    player.y = PLAYER_START_Y;
    player.alive = 1;
    player.direction = 1;
    move_delay = 0;
}

void player_update(void)
{
    uint8_t moved = 0;

    if (!player.alive) return;

    if (move_delay) {
        --move_delay;
        return;
    }

    /* En horizontal solo se avanza sobre una plataforma. */
    if (level_is_platform(player.y)) {
        if (input_left() && player.x > 0) {
            --player.x;
            player.direction = 0;
            moved = 1;
        } else if (input_right() && player.x < SCREEN_WIDTH - 1) {
            ++player.x;
            player.direction = 1;
            moved = 1;
        }
    }

    /* En vertical solo se puede avanzar por una escalera. */
    if (!moved && level_is_ladder(player.x)) {
        if (input_up() && player.y > 6) {
            --player.y;
            moved = 1;
        } else if (input_down() && player.y < 20) {
            ++player.y;
            moved = 1;
        }
    }

    if (moved) move_delay = 4;
}

void player_draw(void)
{
    graphics_draw_text(player.x, player.y, "P");
}

Player *player_get(void)
{
    return &player;
}
