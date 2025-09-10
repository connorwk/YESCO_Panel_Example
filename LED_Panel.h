#ifndef _LED_PANEL_H
#define _LED_PANEL_H

typedef union {
    uint8_t all[36];
    struct {
        uint8_t dot_cor[21];
        uint8_t bright_red;
        uint8_t bright_green;
        uint8_t bright_blue;
        uint8_t usrdef_func;
        uint8_t usrdef[2];
        uint8_t resv[9];
    };
} config_latches;

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} ppm_color;

// Color Data
// 35-24 R 23-12 G 11-0 B

// Since we are sending 8 rows at a time this data is packed as follows:
// B11R7 B11R6 ... B11R0 B10R7 ... B10R0

// MSB shifted in first
// We only use 8-bit mode so the colors are packed as following for passing to the PIO
// 31-24 X 23-16 R 15-8 G 7-0 B
// Bit 31 means 

#define BITS_PER_CHIP 288
#define CHIPS_PER_PANEL 4
#define PANELS          2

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

#define RGB_CYCLE_STEP 4

// Pins
#define GSSIN_start 0
#define GSSIN_cnt   8
#define GSSCK       8
#define GSLAT       9
#define GSCKR       10
#define GSCKG       11
#define GSCKB       12
#define BLANK       13
#define TOTAL_PINS  14
#endif