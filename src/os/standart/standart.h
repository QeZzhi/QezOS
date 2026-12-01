/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// standart.h — заголовочный файл стандартного меню приложений
// standart.h — header file for standard applications menu
// ============================================================

#ifndef STANDART_H // Защита от повторного включения | Include guard
#define STANDART_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// runStandartMenu — запустить стандартное меню приложений
// runStandartMenu — launch standard applications menu
// ------------------------------------------------------------
void runStandartMenu(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard