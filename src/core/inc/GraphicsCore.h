#ifndef GRAPHICS_CORE_H
#define GRAPHICS_CORE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void gfx_init(void);
void gfx_clear(uint16_t color);
void gfx_draw_pixel(int x, int y, uint16_t color);
void gfx_draw_hline(int x, int y, int w, uint16_t color);
void gfx_draw_vline(int x, int y, int h, uint16_t color);
void gfx_draw_sprite(int x, int y, const uint16_t* data, int w, int h);
void gfx_fill(uint16_t color);

#ifdef __cplusplus
}
#endif

#endif