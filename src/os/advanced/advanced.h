/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// advanced.h — заголовочный файл меню "Advanced Options"
// advanced.h — header file for "Advanced Options" menu
// ============================================================

#ifndef ADVANCED_H // Защита от повторного включения | Include guard
#define ADVANCED_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// runAdvancedOptionsMenu — запустить меню продвинутых настроек
// runAdvancedOptionsMenu — launch advanced options menu
// ------------------------------------------------------------
void runAdvancedOptionsMenu(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard