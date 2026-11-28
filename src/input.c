#include "game.h"
#include <input.h>

/*
 * Teclado configurable mediante la API de z88dk.
 * Distribucion: O izquierda, P derecha, Q arriba, A abajo, M accion.
 */
static struct in_UDK keyboard;
static uint8_t key_left;
static uint8_t key_right;
static uint8_t key_up;
static uint8_t key_down;
static uint8_t key_fire;

void input_init(void)
{
    keyboard.left  = in_LookupKey('o');
    keyboard.right = in_LookupKey('p');
    keyboard.up    = in_LookupKey('q');
    keyboard.down  = in_LookupKey('a');
    keyboard.fire  = in_LookupKey('m');

    key_left = 0;
    key_right = 0;
    key_up = 0;
    key_down = 0;
    key_fire = 0;
}

void input_update(void)
{
    uint8_t keys;

    keys = (uint8_t)in_JoyKeyboard(&keyboard);

    key_left  = (keys & in_LEFT) != 0;
    key_right = (keys & in_RIGHT) != 0;
    key_up    = (keys & in_UP) != 0;
    key_down  = (keys & in_DOWN) != 0;
    key_fire  = (keys & in_FIRE) != 0;
}

uint8_t input_left(void)  { return key_left; }
uint8_t input_right(void) { return key_right; }
uint8_t input_up(void)    { return key_up; }
uint8_t input_down(void)  { return key_down; }
uint8_t input_fire(void)  { return key_fire; }
