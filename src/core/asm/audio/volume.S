# ============================================================
# volume.S — ассемблерные функции управления громкостью
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# apply_volume_fast — применить громкость к одному сэмплу
# Вход:  a2 = сэмпл, a3 = громкость (0-255)
# Выход: a2 = сэмпл * громкость / 255
# ------------------------------------------------------------
	.global apply_volume_fast
	.type apply_volume_fast, @function
	
apply_volume_fast:
	mull    a4, a2, a3            # a4 = sample * volume (старшие в a5, игнорируем)
	movi    a5, 0x8081            # Магия деления на 255
	slli    a6, a5, 16
	add     a5, a5, a6            # a5 = 0x80808081
	mull    a5, a4, a5            # a5 = a4 * 0x80808081
	srli    a2, a5, 23            # a2 = a5 >> 23
	ret
	
	.size apply_volume_fast, . - apply_volume_fast

# ------------------------------------------------------------
# apply_volume_buffer_fast — применить громкость к буферу
# Вход:  a2 = указатель на буфер, a3 = размер, a4 = громкость
# Выход: buffer[i] = buffer[i] * volume / 255
# ------------------------------------------------------------
	.align 4
	.global apply_volume_buffer_fast
	.type apply_volume_buffer_fast, @function
	
apply_volume_buffer_fast:
	beqz    a3, .Lvol_done
	bltz    a3, .Lvol_done
	
	movi    a5, 0x8081
	slli    a6, a5, 16
	add     a5, a5, a6            # a5 = 0x80808081
	
.Lvol_loop:
	l32i    a6, a2, 0             # a6 = buffer[i]
	mull    a7, a6, a4            # a7 = a6 * volume
	mull    a8, a7, a5            # a8 = a7 * 0x80808081
	srli    a8, a8, 23            # a8 = a8 >> 23
	s32i    a8, a2, 0             # buffer[i] = a8
	
	addi    a2, a2, 4
	addi    a3, a3, -1
	bnez    a3, .Lvol_loop
	
.Lvol_done:
	ret
	
	.size apply_volume_buffer_fast, . - apply_volume_buffer_fast