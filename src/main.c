#include "game.h"

/*
 * PRUEBA TEMPORAL DE ARRANQUE.
 * No llama al motor, al teclado ni al renderizador.
 * Debe mostrar la pantalla en rojo y dejar Fuse operativo.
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
        /*
         * Espera a la interrupción de vídeo del Spectrum.
         * Evita un bucle ocupado que pueda hacer parecer bloqueado Fuse.
         */
        __asm
            halt
        __endasm;
    }

    return 0;
}
