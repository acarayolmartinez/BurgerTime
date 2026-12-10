#include "game.h"

/*
 * Renderizador de caracteres 8x8 usando la fuente de la ROM del Spectrum.
 * No usa stdio: escribe directamente en la memoria de pantalla.
 */

void graphics_init(void)
{
    graphics_clear();
}

void graphics_clear(void)
{
    volatile uint8_t *screen = (volatile uint8_t *)0x4000;
    volatile uint8_t *attributes = (volatile uint8_t *)0x5800;
    uint16_t i;

    for (i = 0; i < 6144; ++i) screen[i] = 0;
    for (i = 0; i < 768; ++i) attributes[i] = 0x07;
}

void graphics_draw_tile(uint8_t x, uint8_t y, uint8_t tile)
{
    if (tile == TILE_PLATFORM) {
        graphics_draw_text(x, y, "-");
    } else if (tile == TILE_LADDER) {
        graphics_draw_text(x, y, "H");
    }
}

void graphics_draw_text(uint8_t x, uint8_t y, const char *text)
{
    volatile uint8_t *attributes = (volatile uint8_t *)0x5800;
    const uint8_t *font = (const uint8_t *)0x3D00;
    uint16_t screen_address;
    uint16_t font_offset;
    uint8_t row;
    uint8_t ch;

    if (y >= SCREEN_HEIGHT) return;

    while (*text && x < SCREEN_WIDTH) {
        ch = (uint8_t)*text++;
        if (ch < 32 || ch > 127) ch = '?';

        font_offset = (uint16_t)(ch - 32) * 8;

        /*
         * Cada columna de caracteres ocupa un byte, no ocho.
         * El salto entre scanlines de una misma celda es 0x100
         * por la organización no lineal de la pantalla del Spectrum.
         */
        screen_address = (uint16_t)(0x4000
            + (((uint16_t)y & 0x18) << 8)
            + (((uint16_t)y & 0x07) << 5)
            + (uint16_t)x);

        for (row = 0; row < 8; ++row) {
            *((volatile uint8_t *)(screen_address + ((uint16_t)row << 8))) =
                font[font_offset + row];
        }

        attributes[(uint16_t)y * SCREEN_WIDTH + x] = 0x07;
        ++x;
    }
}
