# ============================================================
# i2c.S — ассемблерные функции I2C
# ВНИМАНИЕ: Адреса регистров взяты для ESP32-S3.
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# i2c_start_fast — начать передачу I2C (START condition)
# ------------------------------------------------------------
	.global i2c_start_fast
	.type i2c_start_fast, @function
	
i2c_start_fast:
	movi    a2, 0x60013004        # Адрес регистра команд I2C
	movi    a3, 0x00000001        # Бит START
	s32i    a3, a2, 0
	ret
	
	.size i2c_start_fast, . - i2c_start_fast

# ------------------------------------------------------------
# i2c_stop_fast — завершить передачу I2C (STOP condition)
# ------------------------------------------------------------
	.align 4
	.global i2c_stop_fast
	.type i2c_stop_fast, @function
	
i2c_stop_fast:
	movi    a2, 0x60013004        # Адрес регистра команд I2C
	movi    a3, 0x00000002        # Бит STOP
	s32i    a3, a2, 0
	ret
	
	.size i2c_stop_fast, . - i2c_stop_fast

# ------------------------------------------------------------
# i2c_write_byte_fast — записать байт по I2C
# ------------------------------------------------------------
	.align 4
	.global i2c_write_byte_fast
	.type i2c_write_byte_fast, @function
	
i2c_write_byte_fast:
	movi    a3, 0x6001301C        # Адрес регистра данных I2C
	s32i    a2, a3, 0             # Записать байт
	movi    a3, 0x60013004        # Адрес регистра команд
	movi    a4, 0x00000004        # Бит WRITE
	ret
	
	.size i2c_write_byte_fast, . - i2c_write_byte_fast