/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// reset.h — заголовочный файл сброса настроек
// reset.h — settings reset header file
// ============================================================

#ifndef RESET_H // Защита от повторного включения | Include guard
#define RESET_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// resetSettings — сбросить настройки с подтверждением
// resetSettings — reset settings with confirmation
// ------------------------------------------------------------
void resetSettings(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard