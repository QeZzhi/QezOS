/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// m5_shim.cpp — слой абстракции между C-кодом и M5Unified (C++)
// m5_shim.cpp — abstraction layer between C code and M5Unified (C++)
// ============================================================

#include "M5Unified.h"                  // Главная библиотека M5 | Main M5 library
#include "m5_shim.h"                    // Свой заголовок | Own header
#include "freertos/FreeRTOS.h"          // Для FreeRTOS | For FreeRTOS
#include "freertos/task.h"              // Для vTaskDelay | For vTaskDelay
#include <stdarg.h>                     // Для va_list, va_start | For va_list, va_start
#include <stdio.h>                      // Для vsnprintf | For vsnprintf

static M5Canvas canvas(&M5.Lcd);        // Спрайт (Canvas) для быстрой отрисовки | Sprite (Canvas) for fast rendering
static bool canvas_ready = false;       // Флаг: готов ли Canvas | Flag: is Canvas ready

// Глобальный указатель на framebuffer (для ассемблера) | Global framebuffer pointer (for assembly)
// ИСПРАВЛЕНИЕ: Убран extern "C" для переменной с инициализатором
// FIX: Removed extern "C" for variable with initializer
uint16_t* qz_framebuffer = nullptr;

// ------------------------------------------------------------
// Базовые функции M5 (инициализация, обновление, задержка)
// Basic M5 functions (init, update, delay)
// ------------------------------------------------------------
extern "C" void qz_m5_begin(void) { auto cfg = M5.config(); M5.begin(cfg); }         // Запуск M5 | Start M5
extern "C" void qz_m5_update(void) { M5.update(); }                                 // Обновление кнопок | Update buttons
extern "C" void qz_delay(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }            // Задержка (FreeRTOS) | Delay (FreeRTOS)
extern "C" uint32_t qz_millis(void) { return millis(); }                            // Миллисекунды с старта | Milliseconds since start
extern "C" int qz_esp_getFreeHeap(void) { return ESP.getFreeHeap(); }               // Свободная память | Free memory
extern "C" int qz_esp_getFlashChipSize(void) { return ESP.getFlashChipSize(); }     // Размер Flash | Flash size
extern "C" void qz_esp_restart(void) { ESP.restart(); }                             // Перезагрузка | Reboot
extern "C" void qz_m5_set_rotation(int rotation) { M5.Lcd.setRotation(rotation); } // Поворот экрана | Screen rotation

// ------------------------------------------------------------
// Обычный дисплей (прямая запись)
// Normal display (direct write)
// ------------------------------------------------------------
extern "C" void qz_lcd_start_write(void) { M5.Lcd.startWrite(); }                          // Начать запись | Start write
extern "C" void qz_lcd_end_write(void) { M5.Lcd.endWrite(); }                              // Закончить запись | End write
extern "C" void qz_lcd_fillScreen(uint16_t color) { M5.Lcd.fillScreen(color); }            // Заливка экрана | Fill screen
extern "C" void qz_lcd_set_text_color(uint16_t color) { M5.Lcd.setTextColor(color); }      // Цвет текста | Text color
extern "C" void qz_lcd_set_text_size(int size) { M5.Lcd.setTextSize(size); }               // Размер текста | Text size
extern "C" void qz_lcd_set_cursor(int x, int y) { M5.Lcd.setCursor(x, y); }                // Позиция курсора | Cursor position
extern "C" void qz_lcd_print(const char* text) { if (text) M5.Lcd.print(text); }           // Печать строки | Print string
extern "C" void qz_lcd_println(const char* text) { if (text) M5.Lcd.println(text); }       // Печать с переносом | Print with newline
extern "C" void qz_lcd_printf(const char* format, ...) {                                   // Форматированная печать | Formatted print
    if (!format) return;
    va_list args; va_start(args, format);
    char buffer[256]; vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args); M5.Lcd.print(buffer);
}
extern "C" void qz_canvas_draw_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color) { 
    if (canvas_ready) canvas.drawRect(x, y, w, h, color);  // Рисуем прямоугольник на Canvas | Draw rect on Canvas
}

// ------------------------------------------------------------
// Canvas (спрайт для быстрой отрисовки)
// Canvas (sprite for fast rendering)
// ------------------------------------------------------------
extern "C" void qz_canvas_init(void) {
    canvas.createSprite(240, 135);      // Создаем спрайт 240x135 | Create sprite 240x135
    canvas.setTextWrap(true);           // Включаем перенос строк | Enable text wrap
    canvas_ready = true;                // Ставим флаг готовности | Set ready flag
    qz_framebuffer = (uint16_t*)canvas.getBuffer();  // Получаем указатель на буфер | Get buffer pointer
}

extern "C" uint16_t* qz_get_framebuffer(void) {
    return qz_framebuffer;              // Возвращаем указатель | Return pointer
}

extern "C" void qz_canvas_set_font_mono(void) {
    if (canvas_ready) canvas.setFont(&fonts::Font0);  // Моноширинный шрифт | Monospace font
}
extern "C" void qz_canvas_clear(uint16_t color) { if (canvas_ready) canvas.fillSprite(color); }             // Очистка Canvas | Clear Canvas
extern "C" void qz_canvas_set_text_color(uint16_t color) { if (canvas_ready) canvas.setTextColor(color); }  // Цвет текста | Text color
extern "C" void qz_canvas_set_text_size(int size) { if (canvas_ready) canvas.setTextSize(size); }           // Размер текста | Text size
extern "C" void qz_canvas_set_cursor(int x, int y) { if (canvas_ready) canvas.setCursor(x, y); }            // Позиция курсора | Cursor position
extern "C" void qz_canvas_print(const char* text) { if (canvas_ready && text) canvas.print(text); }         // Печать | Print
extern "C" void qz_canvas_println(const char* text) { if (canvas_ready && text) canvas.println(text); }     // Печать с переносом | Print with newline
extern "C" void qz_canvas_push(void) { if (canvas_ready) canvas.pushSprite(0, 0); }                         // Отправка на экран | Push to screen
extern "C" void qz_canvas_printf(const char* format, ...) {                                                  // Форматированная печать | Formatted print
    if (!canvas_ready || !format) return;
    va_list args;
    va_start(args, format);
    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    canvas.print(buffer);
}

// ------------------------------------------------------------
// Кнопки (A, B, долгое нажатие)
// Buttons (A, B, long press)
// ------------------------------------------------------------
extern "C" int qz_btn_a_wasPressed(void) { return M5.BtnA.wasPressed() ? 1 : 0; }           // A нажата | A pressed
extern "C" int qz_btn_b_wasPressed(void) { return M5.BtnB.wasPressed() ? 1 : 0; }           // B нажата | B pressed
extern "C" int qz_btn_a_wasLongPressed(void) { return M5.BtnA.wasHold() ? 1 : 0; }          // A удерживается | A held
extern "C" int qz_btn_a_isPressed(void) { return M5.BtnA.isPressed() ? 1 : 0; }             // A зажата | A is pressed
extern "C" int qz_btn_a_wasReleased(void) { return M5.BtnA.wasReleased() ? 1 : 0; }         // A отпущена | A released

// ------------------------------------------------------------
// Звук
// Sound
// ------------------------------------------------------------
extern "C" void qz_speaker_stop(void) { M5.Speaker.stop(); }                                // Остановить звук | Stop sound
extern "C" void qz_speaker_tone(int a, int b) { M5.Speaker.tone(a, b); }                    // Воспроизвести тон | Play tone