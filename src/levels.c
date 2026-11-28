#include "game.h"

/* Nivel inicial: tres alturas de plataformas y tres escaleras. */
static uint8_t current_level = 1;

static const uint8_t platform_rows[] = { 6, 13, 20 };
static const uint8_t ladder_columns[] = { 5, 15, 26 };

uint8_t level_is_platform(uint8_t y)
{
    uint8_t i;
    for (i = 0; i < sizeof(platform_rows); ++i) {
        if (platform_rows[i] == y) return 1;
    }
    return 0;
}

uint8_t level_is_ladder(uint8_t x)
{
    uint8_t i;
    for (i = 0; i < sizeof(ladder_columns); ++i) {
        if (ladder_columns[i] == x) return 1;
    }
    return 0;
}

void level_init(uint8_t level)
{
    current_level = level ? level : 1;
}

uint8_t level_get_current(void)
{
    return current_level;
}

void level_draw(void)
{
    uint8_t i;
    uint8_t y;
    static const char platform[] = "--------------------------------";
    static const char ladder[] = "H";

    for (i = 0; i < sizeof(platform_rows); ++i) {
        graphics_draw_text(0, platform_rows[i], platform);
    }

    for (i = 0; i < sizeof(ladder_columns); ++i) {
        for (y = 6; y <= 20; ++y) {
            graphics_draw_text(ladder_columns[i], y, ladder);
        }
    }
}
