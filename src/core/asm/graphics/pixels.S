# ============================================================
# pixels.S — ассемблерные функции рисования пикселей и линий
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# draw_pixel_fast — нарисовать пиксель
# Вход: a2 = fb (uint16_t*), a3 = x, a4 = y, a5 = цвет
# ------------------------------------------------------------
	.global draw_pixel_fast
	.type draw_pixel_fast, @function
	
draw_pixel_fast:
	bltz    a3, .Lpix_done
	bltz    a4, .Lpix_done
	movi    a6, 240
	bgeu    a3, a6, .Lpix_done
	movi    a6, 135
	bgeu    a4, a6, .Lpix_done
	
	movi    a6, 135
	mull    a7, a4, a6            # a7 = y * 135 (старшие биты в a8, игнорируем)
	add.n   a7, a7, a3            # a7 = y*135 + x
	slli    a7, a7, 1             # a7 = (y*135 + x) * 2
	add.n   a7, a7, a2            # a7 = fb + смещение
	
	s16i    a5, a7, 0             # Записать цвет
	
.Lpix_done:
	ret
	
	.size draw_pixel_fast, . - draw_pixel_fast

# ------------------------------------------------------------
# draw_hline_fast — нарисовать горизонтальную линию
# Вход: a2 = fb, a3 = x, a4 = y, a5 = w, a6 = color
# ------------------------------------------------------------
	.align 4
	.global draw_hline_fast
	.type draw_hline_fast, @function
	
draw_hline_fast:
	bltz    a3, .Lhline_done
	bltz    a4, .Lhline_done
	beqz    a5, .Lhline_done
	bltz    a5, .Lhline_done
	
	movi    a7, 135
	mull    a8, a4, a7
	add.n   a8, a8, a3
	slli    a8, a8, 1
	add.n   a8, a8, a2            # a8 = адрес начала
	
.Lhline_loop:
	s16i    a6, a8, 0
	addi    a8, a8, 2
	addi    a5, a5, -1
	bnez    a5, .Lhline_loop
	
.Lhline_done:
	ret
	
	.size draw_hline_fast, . - draw_hline_fast

# ------------------------------------------------------------
# draw_vline_fast — нарисовать вертикальную линию
# Вход: a2 = fb, a3 = x, a4 = y, a5 = h, a6 = color
# ------------------------------------------------------------
	.align 4
	.global draw_vline_fast
	.type draw_vline_fast, @function
	
draw_vline_fast:
	bltz    a3, .Lvline_done
	bltz    a4, .Lvline_done
	beqz    a5, .Lvline_done
	bltz    a5, .Lvline_done
	
.Lvline_loop:
	movi    a7, 135
	mull    a8, a4, a7
	add.n   a8, a8, a3
	slli    a8, a8, 1
	add.n   a8, a8, a2
	s16i    a6, a8, 0
	
	addi    a4, a4, 1
	addi    a5, a5, -1
	bnez    a5, .Lvline_loop
	
.Lvline_done:
	ret
	
	.size draw_vline_fast, . - draw_vline_fast