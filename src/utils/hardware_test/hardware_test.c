/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// hardware_test.c — тест аппаратного обеспечения (экран, кнопки, звук, память)
// hardware_test.c — hardware test (screen, buttons, sound, memory)
// ============================================================

#include "hardware_test.h"                              // Свой заголовок | Own header
#include "m5_shim/m5_shim.h"                            // Для qz_*, TFT_* | For qz_*, TFT_*
#include "drivers/display/display.h"                    // Для clear | For clear
#include "drivers/buttons/buttons.h"                    // Для getButtonPress (не используется здесь) | For getButtonPress (not used here)                   // Для gfx_* (ассемблер) | For gfx_* (assembly)
#include "os/advanced/advanced.h"                       // Для runAdvancedOptionsMenu | For runAdvancedOptionsMenu
#include "stdbool.h"                                    // Для bool, true, false | For bool, true, false
#include <stdarg.h>                                     // Для va_list (printf) | For va_list (printf)

// Прототипы функций, чтобы компилятор не ругался (implicit declaration)
// Function prototypes to prevent compiler warnings (implicit declaration)
static void testScreen(void);
static void testButtons(void);
static void testSound(void);
static void testMemory(void);

// ------------------------------------------------------------
// runHardwareTest — запуск полного теста оборудования
// runHardwareTest — run full hardware test
// ------------------------------------------------------------
void runHardwareTest() {
    testScreen();       // Тест экрана | Screen test
    testButtons();      // Тест кнопок | Button test
    testSound();        // Тест звука | Sound test
    testMemory();       // Тест памяти | Memory test

    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_GREEN);           // Зеленый цвет | Green color
    qz_lcd_set_cursor(10, 50);                  // Позиция | Position
    qz_lcd_println("Hardware Test");            // Заголовок | Title
    qz_lcd_set_cursor(10, 80);                  // Позиция | Position
    qz_lcd_println("COMPLETE!");                // Завершено | Complete
    qz_delay(1000);                             // Пауза 1 сек | Delay 1 sec
    
    runAdvancedOptionsMenu();                   // Возврат в меню опций | Return to options menu
}

// ------------------------------------------------------------
// testScreen — тест экрана (заливка цветами)
// testScreen — screen test (fill with colors)
// ------------------------------------------------------------
void testScreen() {
    // Используем нашу функцию из шима (m5_shim.h), которая работает через M5Unified
    // Using our shim function (m5_shim.h) which works via M5Unified
    qz_lcd_fillScreen(0xF800); // Красный | Red
    qz_delay(500);
    
    qz_lcd_fillScreen(0x07E0); // Зеленый | Green
    qz_delay(500);
    
    qz_lcd_fillScreen(0x001F); // Синий | Blue
    qz_delay(500);
    
    qz_lcd_fillScreen(0xFFFF); // Белый | White
    qz_delay(500);
    
    qz_lcd_fillScreen(0x0000); // Черный | Black
    qz_delay(300);
}

// ------------------------------------------------------------
// testButtons — тест кнопок A и B
// testButtons — test buttons A and B
// ------------------------------------------------------------
void testButtons() {
    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_WHITE);           // Белый цвет | White color
    qz_lcd_set_cursor(10, 30);                  // Позиция | Position
    qz_lcd_println("Button Test");              // Заголовок | Title
    qz_lcd_set_cursor(10, 60);                  // Позиция | Position
    qz_lcd_set_text_color(TFT_YELLOW);          // Желтый цвет | Yellow color
    qz_lcd_println("Press A");                  // Инструкция | Instruction
    qz_lcd_set_cursor(10, 90);                  // Позиция | Position
    qz_lcd_println("Press B");                  // Инструкция | Instruction
    
    bool aPressed = false;                      // Флаг: A нажата | Flag: A pressed
    bool bPressed = false;                      // Флаг: B нажата | Flag: B pressed
    
    while (!aPressed || !bPressed) {            // Пока не нажаты обе | While both not pressed
        qz_m5_update();                         // Обновляем состояние кнопок | Update button state
        
        if (qz_btn_a_wasPressed() && !aPressed) { // Если A нажата и еще не отмечена | If A pressed and not marked
            aPressed = true;                    // Ставим флаг | Set flag
            qz_lcd_set_cursor(10, 120);         // Позиция | Position
            qz_lcd_set_text_color(TFT_GREEN);   // Зеленый цвет | Green color
            qz_lcd_println("A: OK");            // Пишем "A: OK" | Print "A: OK"
        }
        
        if (qz_btn_b_wasPressed() && !bPressed) { // Если B нажата и еще не отмечена | If B pressed and not marked
            bPressed = true;                    // Ставим флаг | Set flag
            qz_lcd_set_cursor(10, 150);         // Позиция | Position
            qz_lcd_set_text_color(TFT_GREEN);   // Зеленый цвет | Green color
            qz_lcd_println("B: OK");            // Пишем "B: OK" | Print "B: OK"
        }
        
        qz_delay(50);                           // Пауза для антидребезга | Delay for debouncing
    }
    
    qz_delay(1000);                             // Пауза перед следующим тестом | Delay before next test
}

// ------------------------------------------------------------
// testSound — тест звука (два тона)
// testSound — sound test (two tones)
// ------------------------------------------------------------
void testSound() {
    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_WHITE);           // Белый цвет | White color
    qz_lcd_set_cursor(10, 20);                  // Позиция | Position
    qz_lcd_println("Sound Test");               // Заголовок | Title
    qz_lcd_set_cursor(10, 60);                  // Позиция | Position
    qz_lcd_println("Playing beep...");          // Пишем "Playing beep..." | Print "Playing beep..."
    qz_speaker_tone(1000, 200);                 // Тон 1000 Гц, 200 мс | Tone 1000 Hz, 200 ms
    qz_delay(500);                              // Пауза | Delay
    qz_speaker_tone(2000, 200);                 // Тон 2000 Гц, 200 мс | Tone 2000 Hz, 200 ms
    qz_delay(500);                              // Пауза | Delay
    qz_speaker_stop();                          // Остановить звук | Stop sound
    qz_delay(500);                              // Пауза | Delay
}

// ------------------------------------------------------------
// testMemory — тест памяти (свободная RAM и Flash)
// testMemory — memory test (free RAM and Flash)
// ------------------------------------------------------------
void testMemory() {
    clear();                                    // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_WHITE);           // Белый цвет | White color
    qz_lcd_set_cursor(10, 20);                  // Позиция | Position
    qz_lcd_println("Memory Test");              // Заголовок | Title
    
    qz_lcd_set_cursor(10, 60);                  // Позиция | Position
    qz_lcd_printf("Free RAM: %d bytes\n", qz_esp_getFreeHeap()); // Свободная RAM в байтах | Free RAM in bytes
    qz_lcd_set_cursor(10, 90);                  // Позиция | Position
    qz_lcd_printf("Free RAM: %d KB\n", qz_esp_getFreeHeap() / 1024); // Свободная RAM в КБ | Free RAM in KB
    qz_lcd_set_cursor(10, 120);                 // Позиция | Position
    qz_lcd_printf("Flash: %d MB\n", qz_esp_getFlashChipSize() / 1024 / 1024); // Размер Flash в МБ | Flash size in MB
    
    qz_delay(3000);                             // Пауза 3 сек | Delay 3 sec
}