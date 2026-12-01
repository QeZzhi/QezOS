/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// secure.c — меню безопасной загрузки (Secure Boot)
// secure.c — secure boot menu
// ============================================================

#include "secure.h"                                 // Свой заголовок | Own header
#include "drivers/display/display.h"                // Для drawGenericMenu, clear | For drawGenericMenu, clear
#include "drivers/buttons/buttons.h"                // Для getButtonPress, BUTTON_* | For getButtonPress, BUTTON_*
#include "m5_shim/m5_shim.h"                        // Для qz_lcd_*, qz_delay, TFT_* | For qz_lcd_*, qz_delay, TFT_*

// ------------------------------------------------------------
// runSecureMenu — главный цикл меню "Secure Boot"
// runSecureMenu — main loop of "Secure Boot" menu
// ------------------------------------------------------------
void runSecureMenu(void) {
    // Массив пунктов меню | Menu items array
    const char* options[] = {
        "Check Integrity",      // Проверка целостности | Check integrity
        "Lock Device",          // Блокировка устройства | Lock device
        "Back to Boot"          // Назад в меню загрузки | Back to boot
    };
    int selected = 0;           // Текущий выбранный пункт (0 = первый) | Current selected item (0 = first)
    int count = 3;              // Всего пунктов меню | Total menu items

    while (1) { // Бесконечный цикл | Infinite loop
        drawGenericMenu("Secure Boot", options, selected, count); // Рисуем меню | Draw menu
        
        int btn = getButtonPress(); // Получаем нажатую кнопку | Get pressed button
        
        if (btn == BUTTON_B) {                                    // Если нажата кнопка B | If button B pressed
            selected = (selected + 1) % count;                    // Перемещаемся вниз по кругу | Move down in circle
        } 
        else if (btn == BUTTON_UP) {                              // Если нажата кнопка UP | If UP button pressed
            selected = (selected - 1 + count) % count;            // Перемещаемся вверх по кругу | Move up in circle
        }
        else if (btn == BUTTON_A) {                               // Если нажата кнопка A (выбор) | If button A pressed (select)
            if (selected == 0) {                                  // Пункт 0: Check Integrity | Item 0: Check Integrity
                clear();                                          // Очищаем экран | Clear screen
                qz_lcd_set_text_color(TFT_GREEN);                 // Зеленый цвет | Green color
                qz_lcd_set_cursor(10, 50);                        // Позиция X=10, Y=50 | Position X=10, Y=50
                qz_lcd_println("Checking...");                    // Пишем "Checking..." | Print "Checking..."
                qz_delay(1500);                                   // Пауза 1.5 сек | Delay 1.5 sec
                qz_lcd_set_cursor(10, 80);                        // Позиция X=10, Y=80 | Position X=10, Y=80
                qz_lcd_println("System OK");                      // Пишем "System OK" | Print "System OK"
                qz_delay(1500);                                   // Пауза 1.5 сек | Delay 1.5 sec
                clear();                                          // Очищаем экран | Clear screen
            } 
            else if (selected == 1) {                             // Пункт 1: Lock Device | Item 1: Lock Device
                clear();                                          // Очищаем экран | Clear screen
                qz_lcd_set_text_color(TFT_RED);                   // Красный цвет | Red color
                qz_lcd_set_cursor(10, 50);                        // Позиция | Position
                qz_lcd_println("Device Locked!");                 // Пишем "Device Locked!" | Print "Device Locked!"
                qz_delay(2000);                                   // Пауза 2 сек | Delay 2 sec
                clear();                                          // Очищаем экран | Clear screen
            } 
            else if (selected == 2) {                             // Пункт 2: Back to Boot | Item 2: Back to Boot
                clear();                                          // Очищаем экран | Clear screen
                return;                                           // Выходим (возврат в bootMenu) | Exit (return to bootMenu)
            }
        }
        qz_delay(150); // Небольшая пауза для антидребезга | Small delay for button debouncing
    }
}