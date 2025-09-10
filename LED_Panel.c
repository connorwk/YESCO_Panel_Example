#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"

#include "LED_Panel.h"
#include "gssin.pio.h"
#include "gsck.pio.h"

config_latches config;

void gssin_init(PIO pio, uint sm, uint offset) {
    gssin_program_init(pio, sm, offset);
    pio_sm_set_enabled(pio, sm, true);
}

void gsck_init(PIO pio, uint sm, uint offset) {
    gsck_program_init(pio, sm, offset);
    pio_sm_set_enabled(pio, sm, true);
    pio_sm_put_blocking(pio, sm, 4095);
}

uint buff[(BITS_PER_CHIP * 8 * CHIPS_PER_PANEL * PANELS)/32];

#define PIXEL_WORDCNT 9
#define COLOR_OFFSET 3

#define BLUE_OFFSET 0
#define GREEN_OFFSET 3
#define RED_OFFSET 6

#define HEIGHT 32
#define WIDTH 16

#if HEIGHT*WIDTH != PANELS*256
#error "HEIGHT and WIDTH must match pixel count of defined panels."
#endif

ppm_color ppm[HEIGHT][WIDTH] = {
    {(ppm_color){.red = 255, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 10, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 10, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 10, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 10, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 10}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 10}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 10}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 10}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 10, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 10, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 10, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 10, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},},
    {(ppm_color){.red = 0, .green = 0, .blue = 255}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0}, (ppm_color){.red = 0, .green = 0, .blue = 0},}
};

void write_config(PIO pio, uint gssin_sm) {
    uint bit, curr_byte, output_word;
    gpio_put(GSLAT, 1);
    for (uint x = 0; x < CHIPS_PER_PANEL * PANELS; x++){
        bit = BITS_PER_CHIP;
        do {
            output_word = 0;
            bit--;
            curr_byte = config.all[bit/8];
            if (curr_byte & (0x01 << (bit%8))) {
                output_word |= 0x000000FF;
            }
            bit--;
            if (curr_byte & (0x01 << (bit%8))) {
                output_word |= 0x0000FF00;
            }
            bit--;
            if (curr_byte & (0x01 << (bit%8))) {
                output_word |= 0x00FF0000;
            }
            bit--;
            if (curr_byte & (0x01 << (bit%8))) {
                output_word |= 0xFF000000;
            }
            pio_sm_put_blocking(pio, gssin_sm, output_word);
        } while (bit > 0);
    }

    while (!pio_sm_is_tx_fifo_empty(pio, gssin_sm)) {}
    sleep_us(1);
    gpio_put(GSLAT, 0);
    sleep_us(1);
    gpio_put(GSLAT, 1);
    sleep_us(1);
    gpio_put(GSLAT, 0);
}

void write_data(PIO pio, uint gssin_sm, uint gsck_sm) {
    // Ask our pwm clock to stall when its finished a cycle
    pio_sm_put_blocking(pio, gsck_sm, 1);
    while (gpio_get(BLANK)) {}

    for (uint x = 0; x < (BITS_PER_CHIP * 8 * CHIPS_PER_PANEL * PANELS)/32; x++){
        pio_sm_put_blocking(pio, gssin_sm, buff[x]);
    }
    while (!pio_sm_is_tx_fifo_empty(pio, gssin_sm)) {}

    sleep_us(1);
    gpio_put(GSLAT, 1); // PWM clock auto restarts here
    sleep_us(1);
    gpio_put(GSLAT, 0);
}

uint convert_x[32] = {
    3, 2, 1, 0, 0, 1, 2, 3, 7, 6, 5, 4, 4, 5, 6, 7, 11, 10, 9, 8, 8, 9, 10, 11, 15, 14, 13, 12, 12, 13, 14, 15
};

void convert_ppm_to_buff(void) {
    int panel_height = HEIGHT / 16;
    int panel_width = WIDTH / 16;
    int curr_bitpos, buff_offset, y_offset, c_shift;

    // PPM:
    //       Y 0
    // X 0 |----
    //     |
    //     |

    // Panels:
    //     |
    //     |
    // X 0 |____
    //      Y 0

    memset(&buff, 0x00, sizeof(buff));
    buff_offset = 0;

    for (int y = panel_height-1; y >= 0; y--) {
        for (int x = 0; x < panel_width; x++) {
            for (int i = 0; i < 32; i++) {
                if (i & 0x04) {y_offset = 1;} else {y_offset = 0;}
                curr_bitpos = 0x80;
                buff_offset++;
                for (int c = 0; c < 8; c++) {
                    if (c == 4) {buff_offset++;}
                    c_shift = (c & 0x03) * 8;
                    if ( ppm[(y*16)+0+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x01000000 >> c_shift); }
                    if ( ppm[(y*16)+2+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x02000000 >> c_shift); }
                    if ( ppm[(y*16)+4+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x04000000 >> c_shift); }
                    if ( ppm[(y*16)+6+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x08000000 >> c_shift); }
                    if ( ppm[(y*16)+8+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x10000000 >> c_shift); }
                    if ( ppm[(y*16)+10+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x20000000 >> c_shift); }
                    if ( ppm[(y*16)+12+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x40000000 >> c_shift); }
                    if ( ppm[(y*16)+14+y_offset][x + convert_x[i]].blue & curr_bitpos ) { buff[buff_offset] |= (0x80000000 >> c_shift); }
                    curr_bitpos = curr_bitpos >> 1;
                }
                buff_offset+=2; // Inc now that we are done the nibble, also skip LSBs

                curr_bitpos = 0x80;
                for (int c = 0; c < 8; c++) {
                    if (c == 4) {buff_offset++;}
                    c_shift = (c & 0x03) * 8;
                    if ( ppm[(y*16)+0+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x01000000 >> c_shift); }
                    if ( ppm[(y*16)+2+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x02000000 >> c_shift); }
                    if ( ppm[(y*16)+4+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x04000000 >> c_shift); }
                    if ( ppm[(y*16)+6+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x08000000 >> c_shift); }
                    if ( ppm[(y*16)+8+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x10000000 >> c_shift); }
                    if ( ppm[(y*16)+10+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x20000000 >> c_shift); }
                    if ( ppm[(y*16)+12+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x40000000 >> c_shift); }
                    if ( ppm[(y*16)+14+y_offset][x + convert_x[i]].green & curr_bitpos ) { buff[buff_offset] |= (0x80000000 >> c_shift); }
                    curr_bitpos = curr_bitpos >> 1;
                }
                buff_offset+=2; // Inc now that we are done the nibble, also skip LSBs

                curr_bitpos = 0x80;
                for (int c = 0; c < 8; c++) {
                    if (c == 4) {buff_offset++;}
                    c_shift = (c & 0x03) * 8;
                    if ( ppm[(y*16)+0+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x01000000 >> c_shift); }
                    if ( ppm[(y*16)+2+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x02000000 >> c_shift); }
                    if ( ppm[(y*16)+4+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x04000000 >> c_shift); }
                    if ( ppm[(y*16)+6+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x08000000 >> c_shift); }
                    if ( ppm[(y*16)+8+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x10000000 >> c_shift); }
                    if ( ppm[(y*16)+10+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x20000000 >> c_shift); }
                    if ( ppm[(y*16)+12+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x40000000 >> c_shift); }
                    if ( ppm[(y*16)+14+y_offset][x + convert_x[i]].red & curr_bitpos ) { buff[buff_offset] |= (0x80000000 >> c_shift); }
                    curr_bitpos = curr_bitpos >> 1;
                }
                buff_offset++;
                //buff_offset+=2; // Inc now that we are done the nibble, also skip LSBs
            }
        }
    }
}

#define RGB_CYCLE_STEP 4

int r, g, b;
int rd, gd, bd;

void rgb_cycle() {
    int tmp_r, tmp_g, tmp_b;
    int tmp_rd, tmp_gd, tmp_bd;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            ppm[y][x].red = (uint8_t)r;
            ppm[y][x].green = (uint8_t)g;
            ppm[y][x].blue = (uint8_t)b;
            r = r + (rd * RGB_CYCLE_STEP);
            g = g + (gd * RGB_CYCLE_STEP);
            b = b + (bd * RGB_CYCLE_STEP);
            if (g > 255) { g = 255; gd = 0; rd = -1; }
            if (r < 0) { r = 0; rd = 0; bd = 1; }
            if (b > 255) { b = 255; bd = 0; gd = -1; }
            if (g < 0) { g = 0; gd = 0; rd = 1; }
            if (r > 255) { r = 255; rd = 0; bd = -1; }
            if (b < 0) { b = 0; bd = 0; gd = 1; }
            if (x == 0 && y == 0) {
                // Save one off from beginning color
                tmp_r = r; tmp_g = g; tmp_b = b;
                tmp_rd = rd; tmp_gd = gd; tmp_bd = bd;
            }
        }
    }
    // Set up for next cycle
    r = tmp_r; g = tmp_g; b = tmp_b;
    rd = tmp_rd; gd = tmp_gd; bd = tmp_bd;
}

int main()
{
    set_sys_clock_khz(125000, true);
    memset(&config, 0xFF, sizeof(config_latches));
    config.usrdef_func = 0x00;
    config.bright_red = 0xFF;
    config.bright_green = 0xFF;
    config.bright_blue = 0xFF;

    memset(&buff, 0x00, sizeof(buff));

    gpio_init(GSLAT);
    gpio_set_dir(GSLAT, GPIO_OUT);
    gpio_pull_up(GSLAT);

    gpio_put(GSLAT, 0);

    PIO pio = pio0;
    uint gssin_offset = pio_add_program(pio, &gssin_program);
    printf("Loaded gssin program at %d\n", gssin_offset);
    gssin_init(pio, 0, gssin_offset);

    uint gsck_offset = pio_add_program(pio, &gsck_program);
    printf("Loaded gsck program at %d\n", gsck_offset);
    gsck_init(pio, 1, gsck_offset);

    sleep_ms(500);

    write_config(pio, 0);
    sleep_ms(100);

    r = 255; g = 0; b = 0;
    rd = 0; gd = 1; bd = 0;

    convert_ppm_to_buff();
    write_data(pio, 0, 1);
    sleep_ms(5000);

    while (true) {
        rgb_cycle();
        convert_ppm_to_buff();
        write_data(pio, 0, 1);
        sleep_ms(10);
    }
}
