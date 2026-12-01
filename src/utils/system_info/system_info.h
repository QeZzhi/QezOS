/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

// ============================================================
// system_info.h — заголовочный файл вывода системной информации
// system_info.h — header file for system information output
// ============================================================

#ifndef SYSTEM_INFO_H // Защита от повторного включения | Include guard
#define SYSTEM_INFO_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ | For C++ compatibility
#ifdef __cplusplus
extern "C" {
#endif

// ------------------------------------------------------------
// showSystemInfo — показать информацию о системе
// showSystemInfo — show system information
// ------------------------------------------------------------
void showSystemInfo(void);

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard