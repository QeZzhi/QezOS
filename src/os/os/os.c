/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// os.c — функции запуска режимов загрузки (Standard, Advanced, Secure)
// os.c — boot mode launch functions (Standard, Advanced, Secure)
// ============================================================

#include "m5_shim/m5_shim.h"                // Для qz_lcd_*, qz_delay, TFT_* | For qz_lcd_*, qz_delay, TFT_*
#include "os.h"                             // Свой заголовок | Own header
#include "drivers/display/display.h"        // Для clear() | For clear()
#include "standart/standart.h"              // Для runStandartMenu | For runStandartMenu
#include "advanced/advanced.h"              // Для runAdvancedOptionsMenu | For runAdvancedOptionsMenu
#include "secure/secure.h"                  // Для runSecureMenu | For runSecureMenu

// ------------------------------------------------------------
// StandartBoot — стандартная загрузка
// StandartBoot — standard boot
// ------------------------------------------------------------
void StandartBoot() {
    clear();                                // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_WHITE);       // Белый цвет текста | White text color
    qz_lcd_set_cursor(20, 50);              // Позиция X=20, Y=50 | Position X=20, Y=50
    qz_lcd_println("QezOS Standard Boot..."); // Пишем сообщение | Print message
    qz_delay(1000);                         // Пауза 1 сек | Delay 1 sec
    clear();                                // Очищаем экран | Clear screen
    runStandartMenu();                      // Запускаем стандартное меню | Launch standard menu
}

// ------------------------------------------------------------
// AdvancedOptionsBoot — загрузка с дополнительными опциями
// AdvancedOptionsBoot — boot with advanced options
// ------------------------------------------------------------
void AdvancedOptionsBoot() {
    clear();                                // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_YELLOW);      // Желтый цвет текста | Yellow text color
    qz_lcd_set_cursor(20, 50);              // Позиция | Position
    qz_lcd_println("QezOS Advanced Options Boot..."); // Пишем сообщение | Print message
    qz_delay(1000);                         // Пауза 1 сек | Delay 1 sec
    clear();                                // Очищаем экран | Clear screen
    runAdvancedOptionsMenu();               // Запускаем меню опций | Launch options menu
}

// ------------------------------------------------------------
// SecureBoot — безопасная загрузка
// SecureBoot — secure boot
// ------------------------------------------------------------
void SecureBoot() {
    clear();                                // Очищаем экран | Clear screen
    qz_lcd_set_text_color(TFT_GREEN);       // Зеленый цвет текста | Green text color
    qz_lcd_set_cursor(20, 50);              // Позиция | Position
    qz_lcd_println("QezOS Secure Boot..."); // Пишем сообщение | Print message
    qz_delay(1000);                         // Пауза 1 сек | Delay 1 sec
    clear();                                // Очищаем экран | Clear screen
    runSecureMenu();                        // Запускаем безопасное меню | Launch secure menu
}