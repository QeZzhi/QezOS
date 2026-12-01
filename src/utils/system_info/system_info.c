/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// system_info.c — вывод информации о системе
// system_info.c — system information output
// ============================================================

#include "system_info.h"                    // Свой заголовок | Own header
#include "m5_shim/m5_shim.h"                // Для qz_*, TFT_* | For qz_*, TFT_*
#include "drivers/display/display.h"        // Для clear() | For clear()
#include "drivers/buttons/buttons.h"        // Для getButtonPress, BUTTON_B | For getButtonPress, BUTTON_B
#include "stdbool.h"                        // Для bool, true | For bool, true

// ------------------------------------------------------------
// showSystemInfo — показать информацию о системе
// showSystemInfo — show system information
// ------------------------------------------------------------
void showSystemInfo() {
    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_CYAN);            // Голубой цвет для заголовка | Cyan color for title
    qz_lcd_set_cursor(10, 10);                  // Позиция X=10, Y=10 | Position X=10, Y=10
    qz_lcd_println("=== System Info ===");      // Заголовок | Title
    
    qz_lcd_set_text_color(TFT_WHITE);           // Белый цвет для текста | White color for text
    qz_lcd_set_cursor(10, 35);                  // Позиция | Position
    qz_lcd_println("QezOS v0.1");               // Версия ОС | OS version
    
    qz_lcd_set_cursor(10, 55);                  // Позиция | Position
    qz_lcd_println("CPU: ESP32-S3");             // Модель CPU | CPU model
    qz_lcd_set_cursor(10, 75);                  // Позиция | Position
    qz_lcd_printf("Freq: %d MHz\n", qz_esp_getFlashChipSize()); // Частота (ЗАГЛУШКА, см. ниже) | Frequency (PLACEHOLDER, see below)
    
    qz_lcd_set_cursor(10, 100);                 // Позиция | Position
    qz_lcd_printf("RAM: %d KB\n", qz_esp_getFreeHeap() / 1024); // Свободная RAM | Free RAM
    
    qz_lcd_set_cursor(10, 120);                 // Позиция | Position
    qz_lcd_printf("Flash: %d MB\n", qz_esp_getFlashChipSize() / 1024 / 1024); // Размер Flash | Flash size
    
    qz_lcd_set_cursor(10, 140);                 // Позиция | Position
    qz_lcd_printf("Uptime: %d s\n", qz_millis() / 1000); // Время работы | Uptime
    
    qz_lcd_set_text_color(TFT_GRAY);            // Серый цвет для подсказки | Gray color for hint
    qz_lcd_set_cursor(10, 180);                 // Позиция | Position
    qz_lcd_println("Press B to return");        // Инструкция | Instruction
    
    while (true) {                              // Бесконечный цикл ожидания | Infinite wait loop
        int btn = getButtonPress();             // Получаем нажатую кнопку | Get pressed button
        if (btn == BUTTON_B) {                  // Если нажата B | If B pressed
            return;                             // Выход | Exit
        }
        qz_delay(100);                          // Пауза для антидребезга | Delay for debouncing
    }
}