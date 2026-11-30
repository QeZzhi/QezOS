# ============================================================
# gpio.S — ассемблерные функции управления GPIO (пинами)
# ВНИМАНИЕ: Адреса регистров взяты для ESP32-S3.
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# gpio_set_fast — установить пин в 1 (высокий уровень)
# ------------------------------------------------------------
	.global gpio_set_fast
	.type gpio_set_fast, @function
	
gpio_set_fast:
	movi    a3, 0x60004008        # Адрес регистра W1TS
	movi    a4, 1
	ssl     a2
	sll     a4, a4
	s32i    a4, a3, 0
	ret
	
	.size gpio_set_fast, . - gpio_set_fast

# ------------------------------------------------------------
# gpio_clear_fast — установить пин в 0 (низкий уровень)
# ------------------------------------------------------------
	.align 4
	.global gpio_clear_fast
	.type gpio_clear_fast, @function
	
gpio_clear_fast:
	movi    a3, 0x6000400C        # Адрес регистра W1TC
	movi    a4, 1
	ssl     a2
	sll     a4, a4
	s32i    a4, a3, 0
	ret
	
	.size gpio_clear_fast, . - gpio_clear_fast

# ------------------------------------------------------------
# gpio_read_fast — прочитать состояние пина
# ------------------------------------------------------------
	.align 4
	.global gpio_read_fast
	.type gpio_read_fast, @function
	
gpio_read_fast:
	movi    a3, 0x6000403C        # Адрес регистра GPIO_IN
	l32i    a4, a3, 0
	movi    a5, 1
	ssl     a2
	sll     a5, a5
	and     a2, a4, a5
	ret
	
	.size gpio_read_fast, . - gpio_read_fast