/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// buttons.c — драйвер кнопок с поддержкой коротких и долгих нажатий
// buttons.c — button driver with short and long press support
// ============================================================

#include "buttons.h"                // Свой заголовок | Own header
#include "m5_shim/m5_shim.h"        // Для qz_btn_*, qz_m5_update | For qz_btn_*, qz_m5_update
#include "stdbool.h"                // Для bool, true, false | For bool, true, false

// ------------------------------------------------------------
// getButtonPress — опрос кнопок и возврат события
// Возвращает: BUTTON_NONE, BUTTON_A, BUTTON_B, BUTTON_UP
// getButtonPress — poll buttons and return event
// Returns: BUTTON_NONE, BUTTON_A, BUTTON_B, BUTTON_UP
// ------------------------------------------------------------
int getButtonPress(void) {
    qz_m5_update(); // Обновляем состояние кнопок (M5Unified) | Update button state (M5Unified)
    
    static bool long_press_active = false; // Флаг: было ли долгое нажатие | Flag: was it a long press
    
    // --- 1. Если кнопку только что зажали --- | --- 1. If button was just pressed ---
    if (qz_btn_a_wasPressed()) {             // Если кнопка A только что нажата | If button A was just pressed
        long_press_active = false;           // Сбрасываем флаг для нового нажатия | Reset flag for new press
    }
    
    // --- 2. Если кнопка зажата долго (срабатывает на 1-й секунде) ---
    // --- 2. If button is held long (triggers on 1st second) ---
    if (qz_btn_a_wasLongPressed()) {         // Если кнопка A удерживается долго | If button A is held long
        long_press_active = true;            // Ставим флаг, что это было долгое нажатие | Set flag that it was a long press
        return BUTTON_UP;                    // Возвращаем "Вверх" | Return "Up"
    } 
    
    // --- 3. Если кнопку отпустили --- | --- 3. If button was released ---
    if (qz_btn_a_wasReleased()) {            // Если кнопка A отпущена | If button A was released
        if (!long_press_active) {            // Если это было короткое нажатие (флага нет) | If it was a short press (no flag)
            return BUTTON_A;                 // Возвращаем выбор (A) | Return selection (A)
        }
        // Если флаг есть, значит это было долгое нажатие.
        // Мы НЕ возвращаем выбор, просто сбрасываем флаг.
        // If flag is set, it was a long press.
        // We DO NOT return selection, just reset the flag.
        long_press_active = false;           // Сбрасываем флаг | Reset flag
    }
    
    // --- 4. Кнопка B (Вниз) --- | --- 4. Button B (Down) ---
    if (qz_btn_b_wasPressed()) return BUTTON_B; // Если нажата B — возвращаем "Вниз" | If B pressed — return "Down"
    
    return BUTTON_NONE; // Ничего не нажато | Nothing pressed
}