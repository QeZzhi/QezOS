/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// m5_shim.h — заголовочный файл слоя абстракции для M5Unified
// m5_shim.h — abstraction layer header for M5Unified
// ============================================================

#ifndef M5_SHIM_H // Защита от повторного включения | Include guard
#define M5_SHIM_H // Определяем макрос-страж | Define guard macro

// ------------------------------------------------------------
// Цвета (RGB565)
// Colors (RGB565)
// ------------------------------------------------------------
#define TFT_RED   0xF800 // Красный | Red
#define TFT_GREEN 0x07E0 // Зеленый | Green
#define TFT_BLUE  0x001F // Синий | Blue
#define TFT_WHITE 0xFFFF // Белый | White
#define TFT_BLACK 0x0000 // Черный | Black
#define TFT_YELLOW 0xFFE0 // Желтый | Yellow
#define TFT_CYAN  0x07FF // Голубой | Cyan
#define TFT_GRAY  0x8410 // Серый | Gray

#include <stdint.h> // Для uint16_t, int32_t | For uint16_t, int32_t

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// База (инициализация, время, память)
// Base (init, time, memory)
// ------------------------------------------------------------
void qz_m5_begin(void);                 // Запуск M5 | Start M5
void qz_m5_update(void);                // Обновление кнопок | Update buttons
void qz_m5_set_rotation(int rotation);  // Поворот экрана | Screen rotation
void qz_delay(uint32_t ms);             // Задержка | Delay
uint32_t qz_millis(void);               // Миллисекунды с старта | Milliseconds since start
int qz_esp_getFreeHeap(void);           // Свободная память | Free memory
int qz_esp_getFlashChipSize(void);      // Размер Flash | Flash size
void qz_esp_restart(void);              // Перезагрузка | Reboot

// ------------------------------------------------------------
// Дисплей (прямая запись, без Canvas)
// Display (direct write, without Canvas)
// ------------------------------------------------------------
void qz_lcd_start_write(void);                              // Начать запись | Start write
void qz_lcd_end_write(void);                                // Закончить запись | End write
void qz_lcd_fillScreen(uint16_t color);                     // Заливка экрана | Fill screen
void qz_lcd_set_text_color(uint16_t color);                 // Цвет текста | Text color
void qz_lcd_set_text_size(int size);                        // Размер текста | Text size
void qz_lcd_set_cursor(int x, int y);                       // Позиция курсора | Cursor position
void qz_lcd_print(const char* text);                        // Печать строки | Print string
void qz_lcd_println(const char* text);                      // Печать с переносом | Print with newline
void qz_lcd_printf(const char* format, ...);                // Форматированная печать | Formatted print

// ------------------------------------------------------------
// Canvas (спрайт для быстрой отрисовки)
// Canvas (sprite for fast rendering)
// ------------------------------------------------------------
void qz_canvas_init(void);                                                          // Инициализация Canvas | Canvas init
void qz_canvas_clear(uint16_t color);                                               // Очистка Canvas | Clear Canvas
void qz_canvas_set_text_color(uint16_t color);                                      // Цвет текста | Text color
void qz_canvas_set_text_size(int size);                                             // Размер текста | Text size
void qz_canvas_set_cursor(int x, int y);                                            // Позиция курсора | Cursor position
void qz_canvas_print(const char* text);                                             // Печать | Print
void qz_canvas_println(const char* text);                                           // Печать с переносом | Print with newline
void qz_canvas_printf(const char* format, ...);                                     // Форматированная печать | Formatted print
void qz_canvas_push(void);                                                          // Отправка на экран | Push to screen
void qz_canvas_draw_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color); // Рисовать прямоугольник | Draw rect
void qz_canvas_set_font_mono(void);                                                 // Моноширинный шрифт | Monospace font

// ------------------------------------------------------------
// Кнопки
// Buttons
// ------------------------------------------------------------
int qz_btn_a_wasPressed(void);      // A нажата | A pressed
int qz_btn_b_wasPressed(void);      // B нажата | B pressed
int qz_btn_a_wasLongPressed(void);  // A удерживается | A held
int qz_btn_a_isPressed(void);       // A зажата | A is pressed
int qz_btn_a_wasReleased(void);     // A отпущена | A released

// ------------------------------------------------------------
// Звук
// Sound
// ------------------------------------------------------------
void qz_speaker_tone(int a, int b); // Воспроизвести тон | Play tone
void qz_speaker_stop(void);         // Остановить звук | Stop sound

// ------------------------------------------------------------
// Framebuffer (для ассемблера)
// Framebuffer (for assembly)
// ------------------------------------------------------------
extern uint16_t* qz_framebuffer;    // Указатель на буфер | Buffer pointer
uint16_t* qz_get_framebuffer(void); // Получить указатель | Get pointer

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard