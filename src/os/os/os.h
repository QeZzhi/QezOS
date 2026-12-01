/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// os.h — заголовочный файл функций режимов загрузки
// os.h — header file for boot mode functions
// ============================================================

#ifndef OS_H // Защита от повторного включения | Include guard
#define OS_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// StandartBoot — стандартная загрузка (обычное меню)
// StandartBoot — standard boot (normal menu)
// ------------------------------------------------------------
void StandartBoot(void);

// ------------------------------------------------------------
// AdvancedOptionsBoot — загрузка с дополнительными опциями
// AdvancedOptionsBoot — boot with advanced options
// ------------------------------------------------------------
void AdvancedOptionsBoot(void);

// ------------------------------------------------------------
// SecureBoot — безопасная загрузка
// SecureBoot — secure boot
// ------------------------------------------------------------
void SecureBoot(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard