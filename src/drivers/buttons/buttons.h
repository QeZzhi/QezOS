/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// buttons.h — заголовочный файл драйвера кнопок
// buttons.h — button driver header file
// ============================================================

#ifndef BUTTONS_H // Защита от повторного включения | Include guard
#define BUTTONS_H // Определяем макрос-страж | Define guard macro

// ------------------------------------------------------------
// Определения кнопок (коды событий)
// Button definitions (event codes)
// ------------------------------------------------------------
#define BUTTON_NONE 0 // Ничего не нажато | Nothing pressed
#define BUTTON_A    1 // Кнопка A (выбор/подтверждение) | Button A (select/confirm)
#define BUTTON_B    2 // Кнопка B (вниз/отмена) | Button B (down/cancel)
#define BUTTON_UP   4 // Кнопка "Вверх" (долгое нажатие A) | Button "Up" (long press A)

// ------------------------------------------------------------
// getButtonPress — опрос кнопок и возврат события
// Возвращает одно из значений: BUTTON_NONE, BUTTON_A, BUTTON_B, BUTTON_UP
// getButtonPress — poll buttons and return event
// Returns one of: BUTTON_NONE, BUTTON_A, BUTTON_B, BUTTON_UP
// ------------------------------------------------------------
int getButtonPress(void);

#endif // Конец include guard | End of include guard