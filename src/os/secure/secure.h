/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// secure.h — заголовочный файл безопасного меню (Secure Boot)
// secure.h — header file for secure boot menu
// ============================================================

#ifndef SECURE_H // Защита от повторного включения | Include guard
#define SECURE_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// runSecureMenu — запустить меню безопасной загрузки
// runSecureMenu — launch secure boot menu
// ------------------------------------------------------------
void runSecureMenu(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard