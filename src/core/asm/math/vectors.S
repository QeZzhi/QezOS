# ============================================================
# vectors.S — операции с 3D-векторами
# ============================================================

	.section .text
	.align 4

# ------------------------------------------------------------
# vec3_dot — скалярное произведение двух 3D-векторов
# Вход: a2 = указатель на A, a3 = указатель на B
# Выход: a2 = A.x*B.x + A.y*B.y + A.z*B.z
# ------------------------------------------------------------
	.global vec3_dot
	.type vec3_dot, @function
	
vec3_dot:
	l32i    a4, a2, 0             # a4 = A.x
	l32i    a5, a3, 0             # a5 = B.x
	mull    a4, a4, a5            # a4 = A.x * B.x
	mov.n   a6, a4                # a6 = результат
	
	l32i    a4, a2, 4             # a4 = A.y
	l32i    a5, a3, 4             # a5 = B.y
	mull    a4, a4, a5            # a4 = A.y * B.y
	add.n   a6, a6, a4            # a6 += A.y * B.y
	
	l32i    a4, a2, 8             # a4 = A.z
	l32i    a5, a3, 8             # a5 = B.z
	mull    a4, a4, a5            # a4 = A.z * B.z
	add.n   a6, a6, a4            # a6 += A.z * B.z
	
	mov.n   a2, a6                # Возвращаем результат
	ret
	
	.size vec3_dot, . - vec3_dot

# ------------------------------------------------------------
# vec3_add — сложение двух 3D-векторов
# Вход: a2 = out, a3 = A, a4 = B
# Выход: out = A + B
# ------------------------------------------------------------
	.align 4
	.global vec3_add
	.type vec3_add, @function
	
vec3_add:
	l32i    a5, a3, 0             # a5 = A.x
	l32i    a6, a4, 0             # a6 = B.x
	add.n   a5, a5, a6
	s32i    a5, a2, 0             # out.x
	
	l32i    a5, a3, 4             # a5 = A.y
	l32i    a6, a4, 4             # a6 = B.y
	add.n   a5, a5, a6
	s32i    a5, a2, 4             # out.y
	
	l32i    a5, a3, 8             # a5 = A.z
	l32i    a6, a4, 8             # a6 = B.z
	add.n   a5, a5, a6
	s32i    a5, a2, 8             # out.z
	
	ret
	
	.size vec3_add, . - vec3_add