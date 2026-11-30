# ============================================================
# spi.S — ассемблерные функции SPI
# ВНИМАНИЕ: Адреса регистров взяты для ESP32-S3.
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# spi_send_byte_fast — отправить один байт по SPI
# ------------------------------------------------------------
	.global spi_send_byte_fast
	.type spi_send_byte_fast, @function
	
spi_send_byte_fast:
	movi    a3, 0x3F000080        # Адрес регистра SPI_W0
	s32i    a2, a3, 0
	movi    a3, 0x3F000024        # Адрес SPI_MISO_DLEN
	movi    a4, 7                 # 7 бит (8 минус 1)
	s32i    a4, a3, 0
	movi    a3, 0x3F000000        # Адрес SPI_CMD
	movi    a4, 0x00000001        # Бит USR (начать передачу)
	s32i    a4, a3, 0
	ret
	
	.size spi_send_byte_fast, . - spi_send_byte_fast