# ============================================================
# memcmp.S — сравнение памяти
# ============================================================

	.section .text
	.align 4

	.global memcmp_fast
	.type memcmp_fast, @function
	
memcmp_fast:
	beqz    a4, .Lequal           # Если n == 0 — равны
	
.Lloop:
	l8ui    a5, a2, 0             # a5 = A[i]
	l8ui    a6, a3, 0             # a6 = B[i]
	bltu    a5, a6, .Lless        # Если A[i] < B[i] — меньше
	bltu    a6, a5, .Lgreater     # Если B[i] < A[i] — значит A[i] > B[i]
	addi    a2, a2, 1             # A++
	addi    a3, a3, 1             # B++
	addi    a4, a4, -1            # n--
	bnez    a4, .Lloop            # Повтор
	
.Lequal:
	movi    a2, 0                 # Равны
	ret
	
.Lless:
	movi    a2, -1                # A < B
	ret
	
.Lgreater:
	movi    a2, 1                 # A > B
	ret
	
	.size memcmp_fast, . - memcmp_fast