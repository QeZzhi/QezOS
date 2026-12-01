/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

#ifndef GLOBAL_COLOR_H
#define GLOBAL_COLOR_H

#include <stdint.h>

// Цвета (RGB565) | Colors (RGB565)
#define TFT_RED   0xF800
#define TFT_GREEN 0x07E0
#define TFT_BLUE  0x001F
#define TFT_WHITE 0xFFFF
#define TFT_BLACK 0x0000
#define TFT_YELLOW 0xFFE0
#define TFT_CYAN  0x07FF
#define TFT_GRAY  0x8410

#ifdef __cplusplus
extern "C" {
#endif

// Глобальная переменная (доступна везде) | Global variable (available everywhere)
extern uint16_t current_global_color;

// Функция для смены цвета | Function to change color
void set_global_color(uint16_t color);
void global_color_menu();
#ifdef __cplusplus
}
#endif

#endif // GLOBAL_COLOR_H