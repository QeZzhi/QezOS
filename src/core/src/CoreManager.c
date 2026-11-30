#include "../inc/CoreManager.h"
#include "../inc/GraphicsCore.h"

// Пока инициализируем только графику. 
// Остальные модули можно добавить позже.
void core_init(void) {
    gfx_init(); 
}