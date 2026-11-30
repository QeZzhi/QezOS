// ============================================================
// display.c — реализация функций отрисовки меню и экранов
// display.c — implementation of menu and screen rendering functions
// ============================================================

#include "display.h"                    // Свой заголовок | Own header
#include <string.h>                     // Для strlen | For strlen
#include "m5_shim/m5_shim.h"            // Для qz_canvas_*, TFT_* | For qz_canvas_*, TFT_*
#include "core/inc/GraphicsCore.h"      // Для gfx_clear | For gfx_clear

// ------------------------------------------------------------
// drawBigTitle — вспомогательная функция для красивого заголовка
// Рисует крупный текст вверху экрана с автоматическим подбором размера
// drawBigTitle — helper function for a nice title
// Draws large text at the top of the screen with automatic size selection
// ------------------------------------------------------------
static void drawBigTitle(const char* title) {
    qz_canvas_set_text_color(TFT_CYAN);  // Голубой цвет текста | Cyan text color
    qz_canvas_set_text_size(3);          // Большой шрифт | Large font
    
    // Примерное центрирование (зависит от длины строки)
    // Approximate centering (depends on string length)
    // Для 240px ширины, если шрифт 3 (~18px на символ), 
    // "QezOS" (5 символов) = 90px. X = (240-90)/2 = 75.
    // For 240px width, if font 3 (~18px per char), 
    // "QezOS" (5 chars) = 90px. X = (240-90)/2 = 75.
    // Для длинных строк (например, "Advanced Options Boot") лучше поставить X=10 или 20, 
    // либо уменьшить шрифт до 2.
    // For long strings (e.g. "Advanced Options Boot") it's better to set X=10 or 20,
    // or reduce font to 2.
    
    if (strlen(title) < 10) {            // Если заголовок короткий | If title is short
        qz_canvas_set_cursor(80, 5);     // Центрируем (примерно) | Center (approximately)
    } else {                             // Если длинный | If long
        qz_canvas_set_text_size(2);      // Для длинных заголовков шрифт поменьше | Smaller font for long titles
        qz_canvas_set_cursor(20, 10);    // Сдвигаем влево | Shift left
    }
    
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
    
    for (int i = 0; i < count; i++) {    // Проходим по всем пунктам | Loop through all items
        qz_canvas_set_cursor(20, 45 + (i * 20)); // Позиция: X=20, Y=45+20*i | Position: X=20, Y=45+20*i
        if (i == selected) {             // Если пункт выбран | If item is selected
            qz_canvas_set_text_color(TFT_CYAN); // Голубой цвет | Cyan color
            qz_canvas_print("> ");       // Рисуем стрелку | Draw arrow
        } else {                         // Если не выбран | If not selected
            qz_canvas_set_text_color(TFT_WHITE); // Белый цвет | White color
            qz_canvas_print("  ");       // Пробелы для выравнивания | Spaces for alignment
        }
        qz_canvas_println(options[i]);   // Печатаем текст пункта | Print item text
    }
    
    // Обводка | Border
    qz_canvas_draw_rect(0, 0, 240, 135, TFT_CYAN);  // Внешняя рамка | Outer border
    qz_canvas_draw_rect(1, 1, 238, 133, TFT_CYAN);  // Внутренняя рамка (толще) | Inner border (thicker)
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
    
    for (int i = 0; i < count; i++) {    // Проходим по всем пунктам | Loop through all items
        qz_canvas_set_cursor(20, 45 + (i * 20)); // Подняли пункты, чтобы влезли под большой заголовок | Raised items to fit under large title
        if (i == selected) {             // Если выбран | If selected
            qz_canvas_set_text_color(TFT_CYAN); // Голубой | Cyan
            qz_canvas_print("> ");       // Стрелка | Arrow
        } else {                         // Если нет | If not
            qz_canvas_set_text_color(TFT_WHITE); // Белый | White
            qz_canvas_print("  ");       // Пробелы | Spaces
        }
        qz_canvas_println(options[i]);   // Текст пункта | Item text
    }
    
    // Обводка | Border
    qz_canvas_draw_rect(0, 0, 240, 135, TFT_CYAN);  // Внешняя | Outer
    qz_canvas_draw_rect(1, 1, 238, 133, TFT_CYAN);  // Внутренняя | Inner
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
    
    qz_canvas_draw_rect(0, 0, 240, 135, TFT_CYAN);  // Рамка | Border
    qz_canvas_draw_rect(1, 1, 238, 133, TFT_CYAN);  // Рамка | Border
    qz_canvas_push();                    // На экран | To screen
}

// ------------------------------------------------------------
// clear — очистка экрана
// clear — clear screen
// ------------------------------------------------------------
void clear(void) {
    gfx_clear(TFT_BLACK);                // Очищаем через GraphicsCore (ассемблер) | Clear via GraphicsCore (assembly)
    qz_canvas_push();                    // Отправляем на экран | Push to screen
}