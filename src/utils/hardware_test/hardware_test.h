/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// hardware_test.h — заголовочный файл теста оборудования
// hardware_test.h — header file for hardware test
// ============================================================

#ifndef HARDWARE_TEST_H // Защита от повторного включения | Include guard
#define HARDWARE_TEST_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// runHardwareTest — запустить полный тест оборудования
// runHardwareTest — run full hardware test
// ------------------------------------------------------------
void runHardwareTest(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard