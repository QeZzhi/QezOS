#include "m5_shim/m5_shim.h"

uint16_t current_global_color = TFT_CYAN;

void set_global_color(uint16_t color) {
    current_global_color = color;
}