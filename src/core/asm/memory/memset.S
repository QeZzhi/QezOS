# ============================================================
# memset.S — заполнение памяти (оптимизировано по 4 байта)
# ============================================================

	.section .text
	.align 4

	.global memset_fast
	.type memset_fast, @function
	
memset_fast:
	mov.n   a5, a2                # Сохраняем dest для возврата
	extui   a3, a3, 0, 8          # Берем только младший байт значения
	
	# Магия: заполняем 4 байта одним значением
	movi    a8, 0x01010101
	mull    a3, a3, a8            # value * 0x01010101 (байт во всех 4 позициях)
	
	movi    a8, 4                 # Размер блока
	
.Lloop4:
	bltu    a4, a8, .Ltail        # Если n < 4 — на хвост
	s32i    a3, a2, 0             # Пишем 4 байта
	addi    a2, a2, 4             # dest += 4
	addi    a4, a4, -4            # n -= 4
	j       .Lloop4
	
.Ltail:
	beqz    a4, .Ldone            # Если n == 0 — конец
.Lloop1:
	s8i     a3, a2, 0             # Пишем 1 байт
	addi    a2, a2, 1             # dest++
	addi    a4, a4, -1            # n--
	bnez    a4, .Lloop1
	
.Ldone:
	mov.n   a2, a5                # Возвращаем dest
	ret
	
	.size memset_fast, . - memset_fast