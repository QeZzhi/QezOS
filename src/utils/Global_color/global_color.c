/*
 * Copyright (c) 2026 Emir (QeZzhi) - Qez Project
 * File: settings.c
 * Created: 2026-12-01 21:41
 */

#include "m5_shim/m5_shim.h"
#include "drivers/buttons/buttons.h"
#include "drivers/display/display.h"
#include "utils/Global_color/global_color.h"

uint16_t current_global_color = TFT_YELLOW;

void set_global_color(uint16_t color) {
    current_global_color = color;
}

void global_color_menu() {
    const char* options[4] = {"CYAN", "YELLOW", "GREEN", "GRAY"};
    
    int count = 4;
    int selected = 0;
    
    while (1) {
        drawGenericMenu("Set Global Color", options, selected, count);
        
        int btn = getButtonPress();
        if (btn == BUTTON_B) {
            selected = (selected + 1) % count;
        } else if (btn == BUTTON_UP) {
            selected = (selected - 1 + count) % count;
        } else if (btn == BUTTON_A) {
            if (selected == 0) {
                set_global_color(TFT_CYAN);
                qz_delay(500);
                return;
            } else if (btn == BUTTON_A) {
                if (selected == 1) {
                    set_global_color(TFT_YELLOW);
                    qz_delay(500);
                    return;
                } else if (btn == BUTTON_A) {
                    if (selected == 2) {
                        set_global_color(TFT_GREEN);
                        qz_delay(500);
                        return;
                    } else if (btn == BUTTON_A ) {
                        set_global_color(TFT_GRAY);
                        qz_delay(500);
                        return;
                    }
                }
            }
        }
    }
}