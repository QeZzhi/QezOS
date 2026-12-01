// ============================================================
// standart.c — стандартное меню приложений (Apps Menu)
// standart.c — standard applications menu (Apps Menu)
// ============================================================

#include "standart.h"                               // Свой заголовок | Own header
#include "drivers/display/display.h"                // Для drawGenericMenu, clear, printCentered | For drawGenericMenu, clear, printCentered
#include "drivers/buttons/buttons.h"                // Для getButtonPress, BUTTON_* | For getButtonPress, BUTTON_*
#include "m5_shim/m5_shim.h"                        // Для qz_lcd_*, qz_delay, TFT_* | For qz_lcd_*, qz_delay, TFT_*
#include "apps/settings/settings.h"

// ------------------------------------------------------------
// runStandartMenu — главный цикл меню "Apps Menu"
// runStandartMenu — main loop of "Apps Menu"
// ------------------------------------------------------------
void runStandartMenu(void) {
    // Массив пунктов меню (пока заглушки) | Menu items array (placeholders for now)
    const char* apps[] = {
        "None",             // Приложение 1 (пусто) | App 1 (empty)
        "None",             // Приложение 2 (пусто) | App 2 (empty)
        "Settings",             // Приложение 3 (пусто) | App 3 (empty)
        "Back to Boot"      // Назад в меню загрузки | Back to boot menu
    };
    int count = 4;          // Всего пунктов | Total items
    int selected = 0;       // Текущий выбранный пункт | Current selected item

    while (1) { // Бесконечный цикл | Infinite loop
        drawGenericMenu("Apps Menu", apps, selected, count); // Рисуем меню | Draw menu
        
        int btn = getButtonPress(); // Получаем нажатую кнопку | Get pressed button
        
        if (btn == BUTTON_B) {                                    // Если нажата кнопка B | If button B pressed
            selected = (selected + 1) % count;                    // Перемещаемся вниз | Move down
        } 
        else if (btn == BUTTON_UP) {                              // Если нажата кнопка UP | If UP button pressed
            selected = (selected - 1 + count) % count;            // Перемещаемся вверх | Move up
        }
        else if (btn == BUTTON_A) {                               // Если нажата кнопка A (выбор) | If button A pressed (select)
            if (btn == BUTTON_A) {
                if (selected == 2) {
                    qz_canvas_clear(TFT_BLACK);
                    settings_menu();
                    qz_canvas_clear(TFT_BLACK);
                }
            }
            else if (selected == 3) {                                  // Пункт 3: Back to Boot | Item 3: Back to Boot
                clear();                                          // Очищаем экран | Clear screen
                return;                                           // Выход в Boot Menu | Exit to Boot Menu
            }
            else {                                              // Любой другой пункт (заглушка) | Any other item (placeholder)
                clear();                                          // Очищаем экран | Clear screen
                qz_lcd_set_text_color(TFT_YELLOW);                // Желтый цвет | Yellow color
                qz_lcd_set_cursor(10, 50);                        // Позиция | Position
                qz_lcd_println("Launching app...");               // Пишем "Launching app..." | Print "Launching app..."
                qz_delay(1000);                                   // Пауза 1 сек | Delay 1 sec
                clear();                                          // Очищаем экран | Clear screen
                printCentered("In development", TFT_YELLOW);      // Пишем "In development" по центру | Print "In development" centered
                qz_delay(2000);                                   // Пауза 2 сек | Delay 2 sec
                clear();                                          // Очищаем экран | Clear screen
            }
        }
        qz_delay(150); // Небольшая пауза для антидребезга | Small delay for button debouncing
    }
}