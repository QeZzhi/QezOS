#ifndef M5_SHIM_H
#define M5_SHIM_H

#define TFT_RED   0xF800
#define TFT_GREEN 0x07E0
#define TFT_BLUE  0x001F
#define TFT_WHITE 0xFFFF
#define TFT_BLACK 0x0000
#define TFT_YELLOW 0xFFE0
#define TFT_CYAN  0x07FF
#define TFT_GRAY  0x8410

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// База
void qz_m5_begin(void);
void qz_m5_update(void);
void qz_m5_set_rotation(int rotation);
void qz_delay(uint32_t ms);
uint32_t qz_millis(void);
int qz_esp_getFreeHeap(void);
int qz_esp_getFlashChipSize(void);
void qz_esp_restart(void);

// Дисплей (прямой)
void qz_lcd_start_write(void);
void qz_lcd_end_write(void);
void qz_lcd_fillScreen(uint16_t color);
void qz_lcd_set_text_color(uint16_t color);
void qz_lcd_set_text_size(int size);
void qz_lcd_set_cursor(int x, int y);
void qz_lcd_print(const char* text);
void qz_lcd_println(const char* text);  
void qz_lcd_printf(const char* format, ...);  

// Canvas (Спрайты)
void qz_canvas_printf(const char* format, ...);
void qz_canvas_init(void);
void qz_canvas_clear(uint16_t color);
void qz_canvas_set_text_color(uint16_t color);
void qz_canvas_set_text_size(int size);
void qz_canvas_set_cursor(int x, int y);
void qz_canvas_print(const char* text);
void qz_canvas_println(const char* text);
void qz_canvas_push(void);
void qz_canvas_draw_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color);
void qz_canvas_set_font_mono(void);
// Кнопки
int qz_btn_a_wasPressed(void);
int qz_btn_b_wasPressed(void);
int qz_btn_a_wasLongPressed(void);
int qz_btn_a_isPressed(void);
int qz_btn_a_wasReleased(void);
// Звук
void qz_speaker_tone(int a, int b);
void qz_speaker_stop(void);

int qz_btn_a_isPressed(void);
int qz_btn_a_wasReleased(void);


extern uint16_t* qz_framebuffer;
uint16_t* qz_get_framebuffer(void);

#ifdef __cplusplus
}
#endif

#endif