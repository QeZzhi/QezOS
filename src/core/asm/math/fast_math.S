# ============================================================
# fast_math.S — базовые математические функции (Xtensa)
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# fast_abs_int — модуль числа
# Вход: a2 = число
# Выход: a2 = |a2|
# ------------------------------------------------------------
	.global fast_abs_int
	.type fast_abs_int, @function
	
fast_abs_int:
	abs     a2, a2                # a2 = |a2|
	ret
	
	.size fast_abs_int, . - fast_abs_int

# ------------------------------------------------------------
# fast_min_int — минимум из двух чисел
# Вход: a2 = первое, a3 = второе
# Выход: a2 = min(a2, a3)
# ------------------------------------------------------------
	.align 4
	.global fast_min_int
	.type fast_min_int, @function
	
fast_min_int:
	min     a2, a2, a3            # a2 = min(a2, a3)
	ret
	
	.size fast_min_int, . - fast_min_int

# ------------------------------------------------------------
# fast_max_int — максимум из двух чисел
# Вход: a2 = первое, a3 = второе
# Выход: a2 = max(a2, a3)
# ------------------------------------------------------------
	.align 4
	.global fast_max_int
	.type fast_max_int, @function
	
fast_max_int:
	max     a2, a2, a3            # a2 = max(a2, a3)
	ret
	
	.size fast_max_int, . - fast_max_int