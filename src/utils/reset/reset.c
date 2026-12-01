/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// reset.c — сброс настроек с подтверждением
// reset.c — settings reset with confirmation
// ============================================================

#include "reset.h"                          // Свой заголовок | Own header
#include "m5_shim/m5_shim.h"                // Для qz_*, TFT_* | For qz_*, TFT_*
#include "drivers/display/display.h"        // Для clear() | For clear()
#include "drivers/buttons/buttons.h"        // Для getButtonPress, BUTTON_* | For getButtonPress, BUTTON_*
#include "stdbool.h"                        // Для bool, true | For bool, true

// ------------------------------------------------------------
// resetSettings — показать диалог подтверждения и сбросить настройки
// resetSettings — show confirmation dialog and reset settings
// ------------------------------------------------------------
void resetSettings() {
    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_RED);             // Красный цвет для заголовка | Red color for title
    qz_lcd_set_cursor(10, 20);                  // Позиция X=10, Y=20 | Position X=10, Y=20
    qz_lcd_println("Reset Settings");           // Заголовок | Title
    qz_lcd_set_text_color(TFT_WHITE);           // Белый цвет для текста | White color for text
    qz_lcd_set_cursor(10, 60);                  // Позиция | Position
    qz_lcd_println("Are you sure?");            // Вопрос | Question
    qz_lcd_set_text_color(TFT_YELLOW);          // Желтый цвет для инструкций | Yellow color for instructions
    qz_lcd_set_cursor(10, 100);                 // Позиция | Position
    qz_lcd_println("A = Confirm");              // Инструкция A | Instruction A
    qz_lcd_set_cursor(10, 130);                 // Позиция | Position
    qz_lcd_println("B = Cancel");               // Инструкция B | Instruction B
    
    while (true) {                              // Бесконечный цикл ожидания | Infinite wait loop
        int btn = getButtonPress();             // Получаем нажатую кнопку | Get pressed button
        
        if (btn == BUTTON_A) {                  // Если подтвердили | If confirmed
            clear();                            // Очищаем экран | Clear screen
            qz_lcd_set_text_color(TFT_GREEN);   // Зеленый цвет | Green color
            qz_lcd_set_cursor(10, 80);          // Позиция | Position
            qz_lcd_println("Resetting");        // Пишем "Resetting" | Print "Resetting"
            qz_delay(1000);                     // Пауза 1 сек | Delay 1 sec
            
            qz_esp_restart();                   // Перезагрузка устройства | Reboot device
        }
        else if (btn == BUTTON_B) {             // Если отменили | If cancelled
            return;                             // Выход из функции | Exit function
        }
        
        qz_delay(100);                          // Пауза для антидребезга | Delay for debouncing
    }
}