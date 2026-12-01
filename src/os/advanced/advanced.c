/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// advanced.c — меню дополнительных опций (Advanced Options)
// advanced.c — advanced options menu
// ============================================================

#include "advanced.h"                                   // Свой заголовок | Own header
#include "drivers/display/display.h"                    // Для drawGenericMenu, clear | For drawGenericMenu, clear
#include "drivers/buttons/buttons.h"                    // Для getButtonPress, BUTTON_* | For getButtonPress, BUTTON_*
#include "m5_shim/m5_shim.h"                            // Для qz_delay, qz_lcd_println | For qz_delay, qz_lcd_println
#include "utils/system_info/system_info.h"              // Для showSystemInfo | For showSystemInfo
#include "utils/hardware_test/hardware_test.h"          // Для runHardwareTest | For runHardwareTest
#include "utils/reset/reset.h"                          // Для resetSettings | For resetSettings

// ------------------------------------------------------------
// runAdvancedOptionsMenu — главный цикл меню "Advanced Options"
// runAdvancedOptionsMenu — main loop of "Advanced Options" menu
// ------------------------------------------------------------
void runAdvancedOptionsMenu(void) {
    // Массив пунктов меню | Menu items array
    const char* options[] = {
        "System Info",          // Информация о системе | System info
        "Hardware Test",        // Тест железа | Hardware test
        "Reset Settings",       // Сброс настроек | Reset settings
        "Back to Boot"          // Назад в меню загрузки | Back to boot menu
    };
    int selected = 0;           // Текущий выбранный пункт (0 = первый) | Current selected item (0 = first)
    int count = 4;              // Всего пунктов меню | Total menu items

    while (1) { // Бесконечный цикл | Infinite loop
        drawGenericMenu("Advanced Options", options, selected, count); // Рисуем меню | Draw menu
        
        int btn = getButtonPress(); // Получаем нажатую кнопку | Get pressed button
        
        if (btn == BUTTON_B) {                                    // Если нажата кнопка B | If button B pressed
            selected = (selected + 1) % count;                    // Перемещаемся вниз по кругу | Move down in circle
        } 
        else if (btn == BUTTON_UP) {                              // Если нажата кнопка UP | If UP button pressed
            selected = (selected - 1 + count) % count;            // Перемещаемся вверх по кругу | Move up in circle
        }
        else if (btn == BUTTON_A) {                               // Если нажата кнопка A (выбор) | If button A pressed (select)
            if (selected == 0) {                                  // Пункт 0: System Info | Item 0: System Info
                clear();                                          // Очищаем экран | Clear screen
                showSystemInfo();                                 // Показываем информацию | Show info
                qz_delay(2000);                                   // Пауза 2 сек | Delay 2 sec
                clear();                                          // Очищаем экран | Clear screen
            } 
            else if (selected == 1) {                             // Пункт 1: Hardware Test | Item 1: Hardware Test
                clear();                                          // Очищаем экран | Clear screen
                runHardwareTest();                                // Запускаем тест | Run test
            } 
            else if (selected == 2) {                             // Пункт 2: Reset Settings | Item 2: Reset Settings
                clear();                                          // Очищаем экран | Clear screen
                qz_lcd_println("Resetting...");                   // Пишем "Resetting..." | Print "Resetting..."
                qz_delay(1000);                                   // Пауза 1 сек | Delay 1 sec
                resetSettings();                                  // Сбрасываем настройки | Reset settings
            } 
            else if (selected == 3) {                             // Пункт 3: Back to Boot | Item 3: Back to Boot
                clear();                                          // Очищаем экран | Clear screen
                return;                                           // Выходим из функции (возврат в bootMenu) | Exit function (return to bootMenu)
            }
        }
        qz_delay(150); // Небольшая пауза для антидребезга | Small delay for button debouncing
    }
}