#include "game.h"

/*
 * PRUEBA TEMPORAL DE ARRANQUE.
 * No llama al motor, al teclado ni al renderizador.
 * Si esta prueba funciona, debe mostrar toda la pantalla en rojo.
 */
int main(void)
{
    volatile uint8_t *screen = (volatile uint8_t *)0x4000;
    volatile uint8_t *attributes = (volatile uint8_t *)0x5800;
    uint16_t i;

    for (i = 0; i < 6144; ++i) {
        screen[i] = 0xFF;
    }

    for (i = 0; i < 768; ++i) {
        attributes[i] = 0x02;
    }

    for (;;) {
        /* Espera: la pantalla debe permanecer roja. */
    }

    return 0;
}
