# ============================================================
# mixer.S — ассемблерные функции микширования аудио
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# mix_audio_fast — смешать два сэмпла
# Вход:  a2 = сэмпл A, a3 = сэмпл B
# Выход: a2 = (A + B) / 2
# ------------------------------------------------------------
	.global mix_audio_fast
	.type mix_audio_fast, @function

mix_audio_fast:
	add.n   a2, a2, a3      # a2 = a2 + a3
	srai    a2, a2, 1       # a2 = a2 >> 1 (деление на 2)
	ret
	
	.size mix_audio_fast, . - mix_audio_fast

# ------------------------------------------------------------
# mix_buffer_fast — смешать два буфера
# Вход:  a2 = указатель на out, a3 = указатель на in, a4 = размер
# Выход: out[i] = (out[i] + in[i]) / 2
# ------------------------------------------------------------
	.align 4
	.global mix_buffer_fast
	.type mix_buffer_fast, @function
	
mix_buffer_fast:
	beqz    a4, .Lmix_done
	bltz    a4, .Lmix_done
	
.Lmix_loop:
	l32i    a5, a2, 0       # a5 = out[i]
	l32i    a6, a3, 0       # a6 = in[i]
	add.n   a5, a5, a6
	srai    a5, a5, 1
	s32i    a5, a2, 0       # out[i] = a5
	
	addi    a2, a2, 4       # out++
	addi    a3, a3, 4       # in++
	addi    a4, a4, -1      # size--
	bnez    a4, .Lmix_loop
	
.Lmix_done:
	ret
	
	.size mix_buffer_fast, . - mix_buffer_fast