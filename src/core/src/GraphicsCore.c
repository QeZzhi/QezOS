#include "../inc/GraphicsCore.h"
#include "../inc/asm_graphics.h"

// ВНИМАНИЕ: Эту переменную должен инициализировать m5_shim 
// при старте (передать указатель на реальный буфер экрана M5GFX).
extern uint16_t* qz_framebuffer;

void gfx_init(void) {
    gfx_clear(0x0000);
}

void gfx_clear(uint16_t color) {
    fill_screen_fast(qz_framebuffer, color);
}

void gfx_draw_pixel(int x, int y, uint16_t color) {
    draw_pixel_fast(qz_framebuffer, x, y, color);
}

void gfx_draw_hline(int x, int y, int w, uint16_t color) {
    draw_hline_fast(qz_framebuffer, x, y, w, color);
}

void gfx_draw_vline(int x, int y, int h, uint16_t color) {
    draw_vline_fast(qz_framebuffer, x, y, h, color);
}

void gfx_draw_sprite(int x, int y, const uint16_t* data, int w, int h) {
    draw_sprite_fast(qz_framebuffer, x, y, data, w, h);
}

void gfx_fill(uint16_t color) {
    fill_screen_fast(qz_framebuffer, color);
}