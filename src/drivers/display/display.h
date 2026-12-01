/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// display.h — заголовочный файл драйвера дисплея
// display.h — display driver header file
// ============================================================

#ifndef DISPLAY_H // Защита от повторного включения | Include guard
#define DISPLAY_H // Определяем макрос-страж | Define guard macro

#include <stdint.h>                 // Для uint16_t | For uint16_t
#include "../m5_shim/m5_shim.h"     // Для типов цветов (TFT_*) | For color types (TFT_*)

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// clear — очистка экрана (заливка черным)
// clear — clear screen (fill with black)
// ------------------------------------------------------------
void clear(void);

// ------------------------------------------------------------
// printCentered — вывод текста по центру (упрощенно)
// printCentered — print text centered (simplified)
// ------------------------------------------------------------
void printCentered(const char* text, uint16_t color);

// ------------------------------------------------------------
// drawBootMenu — отрисовка главного меню загрузки
// drawBootMenu — render main boot menu
// ------------------------------------------------------------
void drawBootMenu(const char* options[], int selected, int count);

// ------------------------------------------------------------
// drawGenericMenu — универсальное меню (заголовок + список)
// drawGenericMenu — generic menu (title + list)
// ------------------------------------------------------------
void drawGenericMenu(const char* title, const char* options[], int selected, int count);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard