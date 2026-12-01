/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// bootloader.c — загрузчик и меню загрузки QezOS
// bootloader.c — QezOS bootloader and boot menu
// ============================================================

#include <stdio.h>                     // Для printf (если понадобится) | For printf (if needed)
#include "bootloader.h"                // Свой заголовок | Own header
#include "drivers/display/display.h"   // Для clear(), drawBootMenu() | For clear(), drawBootMenu()
#include "drivers/buttons/buttons.h"   // Для getButtonPress(), BUTTON_A/B/UP | For getButtonPress(), BUTTON_A/B/UP
#include "os/os/os.h"                  // Для StandartBoot(), AdvancedOptionsBoot(), SecureBoot() | For StandartBoot(), AdvancedOptionsBoot(), SecureBoot()
#include "m5_shim/m5_shim.h"           // Для qz_canvas_*, qz_delay, qz_esp_restart | For qz_canvas_*, qz_delay, qz_esp_restart
#include "utils/Global_color/global_color.h"

// ------------------------------------------------------------
// boot_splash — красивая заставка при старте
// Показывает прогресс инициализации системы
// boot_splash — beautiful splash screen at startup
// Shows system initialization progress
// ------------------------------------------------------------
void boot_splash(void) {
    qz_canvas_clear(TFT_BLACK); // Очищаем экран в черный | Clear screen to black
    
    // --- Крупная надпись BOOTING --- | --- Large BOOTING text ---
    qz_canvas_set_text_color(current_global_color);    // Голубой цвет текста | Cyan text color
    qz_canvas_set_text_size(3);            // Большой шрифт | Large font
    qz_canvas_set_cursor(40, 20);          // Позиция X=40, Y=20 | Position X=40, Y=20
    qz_canvas_println("BOOTING");          // Печатаем текст с переносом | Print text with newline
    qz_canvas_draw_rect(0, 55, 240, 1, current_global_color); // Рисуем линию под текстом | Draw line under text
    qz_canvas_push();                      // Отправляем на экран | Push to screen
    qz_delay(800);                         // Пауза 800 мс | Delay 800 ms
    
    qz_canvas_set_text_size(1); // Возвращаем нормальный шрифт | Return to normal font
    
    // --- Строка 1: Init CPU --- | --- Line 1: Init CPU ---
    qz_canvas_set_cursor(20, 70);          // X=20 для текста | X=20 for text
    qz_canvas_set_text_color(TFT_WHITE);   // Белый цвет | White color
    qz_canvas_print("Init CPU...");        // Печатаем текст | Print text
    qz_canvas_set_cursor(160, 70);         // X=160 для [ OK ] | X=160 for [ OK ]
    qz_canvas_set_text_color(TFT_GREEN);   // Зеленый цвет | Green color
    qz_canvas_println("[ OK ]");           // Печатаем статус | Print status
    qz_canvas_push();                      // Отправляем на экран | Push to screen
    qz_delay(500);                         // Пауза 500 мс | Delay 500 ms
    
    // --- Строка 2: Init Display --- | --- Line 2: Init Display ---
    qz_canvas_set_cursor(20, 85);          // X=20 | X=20
    qz_canvas_set_text_color(TFT_WHITE);   // Белый | White
    qz_canvas_print("Init Display...");    // Текст | Text
    qz_canvas_set_cursor(160, 85);         // X=160 | X=160
    qz_canvas_set_text_color(TFT_GREEN);   // Зеленый | Green
    qz_canvas_println("[ OK ]");           // Статус | Status
    qz_canvas_push();                      // На экран | To screen
    qz_delay(500);                         // Пауза | Delay
    
    // --- Строка 3: Mount FS --- | --- Line 3: Mount FS ---
    qz_canvas_set_cursor(20, 100);         // X=20 | X=20
    qz_canvas_set_text_color(TFT_WHITE);   // Белый | White
    qz_canvas_print("Mount FS...");        // Текст | Text
    qz_canvas_set_cursor(160, 100);        // X=160 | X=160
    qz_canvas_set_text_color(TFT_GREEN);   // Зеленый | Green
    qz_canvas_println("[ OK ]");           // Статус | Status
    qz_canvas_push();                      // На экран | To screen
    qz_delay(500);                         // Пауза | Delay
    
    // --- Строка 4: Start m5_shim --- | --- Line 4: Start m5_shim ---
    qz_canvas_set_cursor(20, 115);         // X=20 | X=20
    qz_canvas_set_text_color(TFT_WHITE);   // Белый | White
    qz_canvas_print("Start m5_shim...");   // Текст | Text
    qz_canvas_set_cursor(160, 115);        // X=160 | X=160
    qz_canvas_set_text_color(TFT_GREEN);   // Зеленый | Green
    qz_canvas_println("[ OK ]");           // Статус | Status
    qz_canvas_push();                      // На экран | To screen
    qz_delay(500);                         // Пауза | Delay
    
    qz_canvas_clear(TFT_BLACK);            // Очищаем экран перед меню | Clear screen before menu
    qz_canvas_push();                      // Отправляем | Push
}

// ------------------------------------------------------------
// bootMenu — главное меню загрузки
// Бесконечный цикл: ждет нажатия кнопок и запускает выбранный режим
// bootMenu — main boot menu
// Infinite loop: waits for button presses and launches selected mode
// ------------------------------------------------------------
void bootMenu(void) {
    // Массив пунктов меню | Menu items array
    const char* options[] = {
        "Standart Boot",       // Обычная загрузка | Standard boot
        "Advanced Options",    // Дополнительные опции | Advanced options
        "Secure Boot",         // Безопасная загрузка | Secure boot
        "Reboot"               // Перезагрузка | Reboot
    };
    int selected = 0;          // Текущий выбранный пункт (0 = первый) | Current selected item (0 = first)
    int count = 4;             // Всего пунктов меню | Total menu items
    
    while (1) { // Бесконечный цикл | Infinite loop
        drawBootMenu(options, selected, count); // Рисуем меню с текущим выбором | Draw menu with current selection
        
        int btn = getButtonPress(); // Получаем нажатую кнопку | Get pressed button
        
        if (btn == BUTTON_B) {                           // Если нажата кнопка B | If button B pressed
            selected = (selected + 1) % count;           // Перемещаемся вниз по кругу | Move down in circle
        } 
        else if (btn == BUTTON_UP) {                     // Если нажата кнопка UP | If UP button pressed
            selected = (selected - 1 + count) % count;   // Перемещаемся вверх по кругу | Move up in circle
        }
        else if (btn == BUTTON_A) {                      // Если нажата кнопка A (выбор) | If button A pressed (select)
            if (selected == 0) { clear(); StandartBoot(); }          // Пункт 0: обычная загрузка | Item 0: standard boot
            else if (selected == 1) { clear(); AdvancedOptionsBoot(); } // Пункт 1: расширенные опции | Item 1: advanced options
            else if (selected == 2) { clear(); SecureBoot(); }        // Пункт 2: безопасная загрузка | Item 2: secure boot
            else if (selected == 3) { clear(); qz_esp_restart(); }    // Пункт 3: перезагрузка | Item 3: reboot
        }
        qz_delay(100); // Небольшая пауза для антидребезга кнопок | Small delay for button debouncing
    }
}