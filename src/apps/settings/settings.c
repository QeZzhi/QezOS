/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

#include "m5_shim/m5_shim.h"
#include "drivers/display/display.h"
#include "drivers/buttons/buttons.h"
#include "settings.h"
#include "utils/Global_color/global_color.h"

void settings_menu() {
    const char* options[2] = {"Global Color", "Back"};
    int count = 2;
    int selected = 0;

    while (1)
    {
        drawGenericMenu("System Settings", options, selected, count);
        
        int btn = getButtonPress();
        
        if (btn == BUTTON_B) {
            selected = (selected + 1) % count;
        } else if (btn == BUTTON_UP) {
            selected = (selected - 1 + count) % count;
        } else if (btn == BUTTON_A) {
            if (selected == 0);
            global_color_menu();
            qz_canvas_clear(TFT_BLACK);
            return;
        } else if (btn == BUTTON_A) {
            if (selected == 1) {
                return;
            }
        }

    }
    
    
}