# ============================================================
# sprites.S — ассемблерная функция рисования спрайтов
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# draw_sprite_fast — нарисовать спрайт
# Вход: a2 = fb, a3 = x, a4 = y, a5 = data (const uint16_t*), a6 = w, a7 = h
# ------------------------------------------------------------
	.global draw_sprite_fast
	.type draw_sprite_fast, @function
	
draw_sprite_fast:
	beqz    a6, .Lsprite_done
	bltz    a6, .Lsprite_done
	beqz    a7, .Lsprite_done
	bltz    a7, .Lsprite_done
	
	movi    a8, 135
	mull    a9, a4, a8            # a9 = y * 135 (старшие в a10, игнорируем)
	add.n   a9, a9, a3            # a9 = y*135 + x
	slli    a9, a9, 1
	add.n   a9, a9, a2            # a9 = fb + смещение
	
	movi    a10, 270              # Шаг строки (135 * 2)
	
.Lsprite_row:
	mov.n   a11, a9               # Адрес начала строки
	mov.n   a12, a6               # Счётчик ширины
	
.Lsprite_col:
	l16ui   a13, a5, 0            # Читаем пиксель спрайта
	s16i    a13, a11, 0           # Пишем на экран
	addi    a5, a5, 2             # Следующий пиксель спрайта
	addi    a11, a11, 2           # Следующий пиксель экрана
	addi    a12, a12, -1
	bnez    a12, .Lsprite_col
	
	add.n   a9, a9, a10           # Следующая строка
	addi    a7, a7, -1
	bnez    a7, .Lsprite_row
	
.Lsprite_done:
	ret
	
	.size draw_sprite_fast, . - draw_sprite_fast