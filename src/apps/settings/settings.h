#ifndef BOOTLOADER_H // Защита от повторного включения | Include guard
#define BOOTLOADER_H // Определяем макрос-страж | Define guard macro

// Для совместимости с C++ (если файл подключат из .cpp)
// For C++ compatibility (if included from .cpp)
#ifdef __cplusplus
extern "C" {
#endif

void settings_menu();

// Закрываем блок extern "C" | Close extern "C" block
#ifdef __cplusplus
}
#endif

#endif // Конец include guard | End of include guard