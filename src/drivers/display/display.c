/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// display.c — реализация функций отрисовки меню и экранов
// display.c — implementation of menu and screen rendering functions
// ============================================================

#include "display.h"                    // Свой заголовок | Own header
#include <string.h>                     // Для strlen | For strlen
#include "m5_shim/m5_shim.h"            // Для qz_canvas_*, TFT_* | For qz_canvas_*, TFT_*
#include "utils/Global_color/global_color.h"

// ------------------------------------------------------------
// drawBigTitle — вспомогательная функция для красивого заголовка
// Рисует крупный текст вверху экрана с автоматическим подбором размера
// drawBigTitle — helper function for a nice title
// Draws large text at the top of the screen with automatic size selection
// ------------------------------------------------------------
static void drawBigTitle(const char* title) {
    int len = strlen(title);
    int font_size = 2;      // Базовый шрифт (средний) | Base font (medium)
    int char_width = 12;    // Примерная ширина символа для шрифта 2 | Approx char width for font 2
    int x_pos;

    // Если строка короткая (5 символов и меньше), делаем шрифт больше
    // If string is short (5 chars or less), make font bigger
    if (len <= 5) {
        font_size = 3;
        char_width = 18;    // Ширина символа для шрифта 3 | Char width for font 3
    }

    qz_canvas_set_text_color(current_global_color);
    qz_canvas_set_text_size(font_size);

    // Считаем ширину текста | Calculate text width
    int text_width = len * char_width;

    // Центрируем по горизонтали: X = (240 - text_width) / 2
    // Center horizontally: X = (240 - text_width) / 2
    x_pos = (240 - text_width) / 2;
    if (x_pos < 0) x_pos = 0; // Защита от выхода за левый край | Protection from going off left edge

    // Фиксированный Y=5, чтобы заголовок не прыгал по вертикали
    // Fixed Y=5 so the title doesn't jump vertically
    qz_canvas_set_cursor(x_pos, 5); 
    
    qz_canvas_println(title);            // Печатаем заголовок | Print title
    qz_canvas_set_text_size(1);          // Возвращаем нормальный шрифт | Return to normal font
}
// ------------------------------------------------------------
// drawBootMenu — отрисовка главного меню загрузки
// drawBootMenu — render main boot menu
// ------------------------------------------------------------
void drawBootMenu(const char* options[], int selected, int count) {
    qz_canvas_clear(TFT_BLACK);          // Очищаем экран | Clear screen
    
    drawBigTitle("QezOS");               // Рисуем заголовок "QezOS" | Draw title "QezOS"
    
    for (int i = 0; i < count; i++) {    
    int text_x = 20;                  
    int text_y = 45 + (i * 20);       
    
    qz_canvas_set_cursor(text_x, text_y); 
    
    if (i == selected) {
        qz_canvas_set_text_color(current_global_color); 
        qz_canvas_print("  "); // Просто пробелы вместо стрелки (чтобы текст не смещался)
        
        // Рисуем рамку вокруг выбранного пункта
        qz_canvas_draw_rect(15, text_y - 3, 210, 18, current_global_color);
    } else {
        qz_canvas_set_text_color(TFT_WHITE); 
        qz_canvas_print("  "); // Пробелы для выравнивания
    }
    qz_canvas_println(options[i]);
}
    
    // Обводка | Border
    qz_canvas_draw_rect(0, 0, 240, 135, current_global_color);  // Внешняя рамка | Outer border
    qz_canvas_draw_rect(1, 1, 238, 133, current_global_color);  // Внутренняя рамка (толще) | Inner border (thicker)
    qz_canvas_push();                    // Отправляем на экран | Push to screen
}

// ------------------------------------------------------------
// drawGenericMenu — универсальное меню (заголовок + список)
// drawGenericMenu — generic menu (title + list)
// ------------------------------------------------------------
void drawGenericMenu(const char* title, const char* options[], int selected, int count) {
    qz_canvas_clear(TFT_BLACK);          // Очищаем экран | Clear screen
    
    // Теперь заголовок большой! | Now the title is large!
    drawBigTitle(title);                 // Рисуем заголовок | Draw title
    
    for (int i = 0; i < count; i++) {    
    int text_x = 20;                  
    int text_y = 45 + (i * 20);       
    
    qz_canvas_set_cursor(text_x, text_y); 
    
    if (i == selected) {
        qz_canvas_set_text_color(current_global_color); 
        qz_canvas_print("  "); // Просто пробелы вместо стрелки (чтобы текст не смещался)
        
        // Рисуем рамку вокруг выбранного пункта
        qz_canvas_draw_rect(15, text_y - 3, 210, 18, current_global_color);
    } else {
        qz_canvas_set_text_color(TFT_WHITE); 
        qz_canvas_print("  "); // Пробелы для выравнивания
    }
    qz_canvas_println(options[i]);
}
    
    // Обводка | Border
    qz_canvas_draw_rect(0, 0, 240, 135, current_global_color);  // Внешняя | Outer
    qz_canvas_draw_rect(1, 1, 238, 133, current_global_color);  // Внутренняя | Inner
    qz_canvas_push();                    // На экран | To screen
}

// ------------------------------------------------------------
// printCentered — вывод текста по центру (упрощенно)
// printCentered — print text centered (simplified)
// ------------------------------------------------------------
void printCentered(const char* text, uint16_t color) {
    qz_canvas_clear(TFT_BLACK);          // Очищаем экран | Clear screen
    qz_canvas_set_text_color(color);     // Цвет текста | Text color
    qz_canvas_set_cursor(20, 50);        // Позиция X=20, Y=50 | Position X=20, Y=50
    qz_canvas_println(text);             // Печатаем текст | Print text
    
    qz_canvas_draw_rect(0, 0, 240, 135, current_global_color);  // Рамка | Border
    qz_canvas_draw_rect(1, 1, 238, 133, current_global_color);  // Рамка | Border
    qz_canvas_push();                    // На экран | To screen
}

// ------------------------------------------------------------
// clear — очистка экрана
// clear — clear screen
// ------------------------------------------------------------
void clear(void) {
    qz_canvas_clear(TFT_BLACK);          // Очищаем Canvas черным цветом | Clear Canvas with black
    qz_canvas_push();                    // Отправляем на экран | Push to screen
}