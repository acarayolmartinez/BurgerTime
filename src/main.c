#include "game.h"

/*
 * PRUEBA TEMPORAL DE ARRANQUE.
 * Pinta el fondo de rojo y regresa al BASIC.
 * No usa el motor, el teclado ni el renderizador.
 */
int main(void)
{
    volatile uint8_t *screen = (volatile uint8_t *)0x4000;
    volatile uint8_t *attributes = (volatile uint8_t *)0x5800;
    uint16_t i;

    for (i = 0; i < 6144; ++i) {
        screen[i] = 0x00;
    }

    /* PAPER rojo, tinta negra, brillo y flash desactivados. */
    for (i = 0; i < 768; ++i) {
        attributes[i] = 0x10;
    }

    return 0;
}
