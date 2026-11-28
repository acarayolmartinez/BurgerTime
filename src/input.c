#include "game.h"

/*
 * Lectura directa de la matriz del teclado del ZX Spectrum.
 *
 * No depende de la biblioteca input de z88dk: se leen los puertos
 * de teclado con el bit 0 activo en bajo.
 *
 * Controles QAOPM:
 *   O = izquierda, P = derecha, Q = arriba,
 *   A = abajo, M = accion.
 *
 * La funcion naked devuelve en L una mascara:
 *   bit 0 izquierda, bit 1 derecha, bit 2 arriba,
 *   bit 3 abajo, bit 4 accion.
 */
static uint8_t read_keyboard(void) __naked
{
    __asm
        ld l,#0

        ; Fila DFFE: P (bit 0), O (bit 1)
        ld bc,#0xdffe
        in a,(c)
        bit 1,a
        jr nz, input_no_left
        set 0,l
input_no_left:
        bit 0,a
        jr nz, input_no_right
        set 1,l
input_no_right:

        ; Fila FBFE: Q (bit 0)
        ld bc,#0xfbfe
        in a,(c)
        bit 0,a
        jr nz, input_no_up
        set 2,l
input_no_up:

        ; Fila FDFE: A (bit 0)
        ld bc,#0xfdfe
        in a,(c)
        bit 0,a
        jr nz, input_no_down
        set 3,l
input_no_down:

        ; Fila 7FFE: M (bit 2)
        ld bc,#0x7ffe
        in a,(c)
        bit 2,a
        jr nz, input_no_fire
        set 4,l
input_no_fire:

        ld h,#0
        ret
    __endasm;
}

static uint8_t key_left;
static uint8_t key_right;
static uint8_t key_up;
static uint8_t key_down;
static uint8_t key_fire;

void input_init(void)
{
    key_left = 0;
    key_right = 0;
    key_up = 0;
    key_down = 0;
    key_fire = 0;
}

void input_update(void)
{
    uint8_t keys = read_keyboard();

    key_left  = (keys & 0x01) != 0;
    key_right = (keys & 0x02) != 0;
    key_up    = (keys & 0x04) != 0;
    key_down  = (keys & 0x08) != 0;
    key_fire  = (keys & 0x10) != 0;
}

uint8_t input_left(void)  { return key_left; }
uint8_t input_right(void) { return key_right; }
uint8_t input_up(void)    { return key_up; }
uint8_t input_down(void)  { return key_down; }
uint8_t input_fire(void)  { return key_fire; }
