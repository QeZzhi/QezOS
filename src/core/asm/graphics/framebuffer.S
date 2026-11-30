# ============================================================
# framebuffer.S — ассемблерные функции заливки экрана
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# fill_screen_fast — залить экран цветом
# Вход: a2 = fb (uint16_t*), a3 = цвет (uint16_t)
# ------------------------------------------------------------
	.global fill_screen_fast
	.type fill_screen_fast, @function
	
fill_screen_fast:
	movi    a4, 32400             # 240 * 135 пикселей
	movi    a5, 0                 # Счётчик
	
.Lfill_loop:
	s16i    a3, a2, 0             # Записать цвет (2 байта)
	addi    a2, a2, 2             # Следующий пиксель
	addi    a5, a5, 1             # Счётчик++
	bltu    a5, a4, .Lfill_loop
	ret
	
	.size fill_screen_fast, . - fill_screen_fast

# ------------------------------------------------------------
# clear_screen_fast — очистить экран (залить чёрным)
# Вход: a2 = fb
# ------------------------------------------------------------
	.align 4
	.global clear_screen_fast
	.type clear_screen_fast, @function
	
clear_screen_fast:
	movi    a3, 0
	j       fill_screen_fast
	
	.size clear_screen_fast, . - clear_screen_fast