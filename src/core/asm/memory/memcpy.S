# ============================================================
# memcpy.S — копирование памяти (оптимизировано по 4 байта)
# ============================================================

	.section .text
	.align 4

	.global memcpy_fast
	.type memcpy_fast, @function
	
memcpy_fast:
	mov.n   a5, a2                # Сохраняем dest для возврата
	movi    a6, 4                 # Размер блока
	
.Lloop4:
	bltu    a4, a6, .Ltail        # Если n < 4 — на хвост
	l32i    a7, a3, 0             # Читаем 4 байта из src
	s32i    a7, a2, 0             # Пишем 4 байта в dest
	addi    a3, a3, 4             # src += 4
	addi    a2, a2, 4             # dest += 4
	addi    a4, a4, -4            # n -= 4
	j       .Lloop4
	
.Ltail:
	beqz    a4, .Ldone            # Если n == 0 — конец
.Lloop1:
	l8ui    a7, a3, 0             # Читаем 1 байт
	s8i     a7, a2, 0             # Пишем 1 байт
	addi    a3, a3, 1             # src++
	addi    a2, a2, 1             # dest++
	addi    a4, a4, -1            # n--
	bnez    a4, .Lloop1
	
.Ldone:
	mov.n   a2, a5                # Возвращаем dest
	ret
	
	.size memcpy_fast, . - memcpy_fast