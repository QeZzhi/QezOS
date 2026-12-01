/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// main.cpp — точка входа в QezOS
// main.cpp — QezOS entry point
// ============================================================

#include <Arduino.h>                    // Базовая библиотека Arduino | Base Arduino library
#include "m5_shim/m5_shim.h"            // Слой абстракции M5 | M5 abstraction layer
#include "boot/bootloader.h"            // Загрузчик и меню | Bootloader and menu

#define POWER_HOLD_PIN 4                // Пин удержания питания | Power hold pin

// ------------------------------------------------------------
// setup — вызывается один раз при старте
// setup — called once at startup
// ------------------------------------------------------------
void setup() {
    pinMode(POWER_HOLD_PIN, OUTPUT);    // Настраиваем пин питания как выход | Set power pin as output
    digitalWrite(POWER_HOLD_PIN, HIGH); // Подаем HIGH, чтобы устройство не выключилось | Set HIGH to keep device on
    qz_delay(100);                      // Небольшая пауза для стабилизации | Small delay for stabilization
    
    qz_m5_begin();                      // Инициализация M5 (железо) | M5 initialization (hardware)
    qz_m5_set_rotation(3);              // Поворот экрана (3 = 270 градусов) | Screen rotation (3 = 270 degrees)
    
    qz_canvas_init();                   // Инициализируем Canvas после поворота | Init Canvas after rotation
    boot_splash();                      // Показываем заставку | Show splash screen
    bootMenu();                         // Запускаем меню загрузки | Launch boot menu
}

// ------------------------------------------------------------
// loop — вызывается бесконечно после setup
// loop — called infinitely after setup
// ------------------------------------------------------------
void loop() {
    qz_m5_update();                     // Обновляем состояние кнопок | Update button state
    qz_delay(10);                       // Пауза 10 мс, чтобы не грузить CPU | Delay 10 ms to reduce CPU load
}