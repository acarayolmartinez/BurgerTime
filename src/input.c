#include "game.h"

/*
 * API de teclado de z88dk.
 *
 * Se declaran aqui las dos funciones usadas para evitar colisiones con
 * cabeceras input.h ajenas al include path de algunas instalaciones.
 * Ambas funciones pertenecen a la biblioteca clasica de entrada de z88dk.
 */
extern unsigned int in_LookupKey(unsigned char key) __z88dk_fastcall;
extern unsigned int in_KeyPressed(unsigned int scancode) __z88dk_fastcall;

/* Distribucion QAOPM: O izquierda, P derecha, Q arriba, A abajo, M accion. */
static unsigned int scan_left;
static unsigned int scan_right;
static unsigned int scan_up;
static unsigned int scan_down;
static unsigned int scan_fire;

static uint8_t key_left;
static uint8_t key_right;
static uint8_t key_up;
static uint8_t key_down;
static uint8_t key_fire;

void input_init(void)
{
    scan_left  = in_LookupKey('o');
    scan_right = in_LookupKey('p');
    scan_up    = in_LookupKey('q');
    scan_down  = in_LookupKey('a');
    scan_fire  = in_LookupKey('m');

    key_left = 0;
    key_right = 0;
    key_up = 0;
    key_down = 0;
    key_fire = 0;
}

void input_update(void)
{
    /* in_KeyPressed permite detectar varias teclas simultaneamente. */
    key_left  = (in_KeyPressed(scan_left) != 0);
    key_right = (in_KeyPressed(scan_right) != 0);
    key_up    = (in_KeyPressed(scan_up) != 0);
    key_down  = (in_KeyPressed(scan_down) != 0);
    key_fire  = (in_KeyPressed(scan_fire) != 0);
}

uint8_t input_left(void)  { return key_left; }
uint8_t input_right(void) { return key_right; }
uint8_t input_up(void)    { return key_up; }
uint8_t input_down(void)  { return key_down; }
uint8_t input_fire(void)  { return key_fire; }
