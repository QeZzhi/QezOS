/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// bootloader.h — заголовочный файл загрузчика QezOS
// bootloader.h — QezOS bootloader header file
// ============================================================

#ifndef BOOTLOADER_H // Защита от повторного включения | Include guard
#define BOOTLOADER_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ (если файл подключат из .cpp)
// For C++ compatibility (if included from .cpp)
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// boot_splash — показать заставку при старте
// boot_splash — show splash screen at startup
// ------------------------------------------------------------
void boot_splash(void);

// ------------------------------------------------------------
// bootMenu — показать меню загрузки и обработать выбор
// bootMenu — show boot menu and handle selection
// ------------------------------------------------------------
void bootMenu(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard