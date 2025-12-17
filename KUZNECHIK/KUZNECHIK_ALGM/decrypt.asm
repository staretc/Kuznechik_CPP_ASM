public	_decrypt
.586
.xmm
.model flat
.data

i				dd		?
j				dd		?

.code
_decrypt proc
		push	ebp
		mov		ebp,esp
		push	ecx
		push	esi
		push	edi
		push	ebx

; Все вошедшие параметры хранятся в ebp
; +8 - block, +12 - r_keys, +16 - L_table_precalc_inverse, +20 - S_L_table_precalc, +24 - Pi_table_inverse, +28 - result_block

    ; Загружаем block в xmm0
    mov     eax, [ebp + 8]         ; первый параметр: указатель на ct
    movups  xmm0, [eax]

    ; rk — второй параметр, указываем на последний ключ: rk + 9*16 = rk + 144
    ; но в Go asm: rk+168(SP) — это rk + 160 + 8? Подождите, в GOARCH=386 смещения включают return address
    ; В оригинале: rk+168(SP) — при $0-176 фрейме: pt+8, rk+24, ret+184 ? rk начинается на 24(SP)
    ; 168 - 24 = 144 ? 144 + 16 = 160 байт ? указывает на ПОСЛЕДНИЙ байт после последнего ключа
    ; Но LEAQ rk+168(SP), SI — и потом SUBQ $16, SI несколько раз ? значит, SI изначально указывает
    ; на начало ПОСЛЕДНЕГО ключа +16, т.е. на конец массива rk (rk+160).
    ; Поэтому первый MOVOU (SI) берёт последний ключ после SUBQ $16.
    ; Чтобы проще: устанавливаем SI на rk + 144 (начало 10-го ключа, он же последний)

    mov     esi, [ebp + 12]         ; esi = rk
    add     esi, 32                 ; esi -> r_keys[9] (последний round key)

    mov     ebx, 1000h              ; ebx = 0x1000 = смещение строки в таблице

    ; Первое обратное L-преобразование с помощью L_table_precalc_inverse
    mov     edx, [ebp + 16]

    xor     eax, eax

    ; Байт 0
    pextrb  eax, xmm0, 0
    shl     eax, 4
    add     eax, edx
    movups  xmm2, [eax]

    ; Байт 1..15
    add     edx, ebx
    pextrb  eax, xmm0, 1
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 2
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 3
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 4
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 5
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 6
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 7
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 8
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 9
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 10
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 11
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 12
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 13
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 14
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 15
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    movups  xmm0, xmm2              ; xmm0 = результат первого обратного L

    ; Теперь основные 8 раундов с S_L_table_precalc
    mov     edx, [ebp + 20]
    mov     ecx, edx                ; сохраняем базу

    xor     edi, edi                ; счётчик = 0

decr_loop:
    ; XOR с текущим (обратным) round key
    movups  xmm1, [esi]
    pxor    xmm0, xmm1

    xor     eax, eax

    ; Байт 0
    pextrb  eax, xmm0, 0
    shl     eax, 4
    add     eax, edx
    movups  xmm2, [eax]

    add     edx, ebx
    pextrb  eax, xmm0, 1
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 2
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 3
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 4
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 5
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 6
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 7
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 8
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 9
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 10
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 11
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 12
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 13
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 14
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    add     edx, ebx
    pextrb  eax, xmm0, 15
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    sub     esi, 4                  ; предыдущий round key (идём назад)
    movups  xmm0, xmm2              ; сохраняем промежуточный результат
    mov     edx, ecx                ; восстанавливаем базу SL_dec_lookup

    inc     edi
    cmp     edi, 8
    jl      decr_loop

    ; Финальные шаги: XOR с rk[1], затем обратная ?-подстановка, затем XOR с rk[0]
    movups  xmm1, [esi]             ; rk[1]
    pxor    xmm0, xmm1
    sub     esi, 4                  ; теперь esi -> rk[0]

    ; Обратная ?-подстановка через Pi_table_inverse (таблица 256 байт)
    mov     edx, [ebp + 24]

    xorps   xmm2, xmm2               ; очищаем xmm2

    pextrb  eax, xmm0, 0
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 0

    pextrb  eax, xmm0, 1
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 1

    pextrb  eax, xmm0, 2
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 2

    pextrb  eax, xmm0, 3
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 3

    pextrb  eax, xmm0, 4
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 4

    pextrb  eax, xmm0, 5
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 5

    pextrb  eax, xmm0, 6
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 6

    pextrb  eax, xmm0, 7
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 7

    pextrb  eax, xmm0, 8
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 8

    pextrb  eax, xmm0, 9
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 9

    pextrb  eax, xmm0, 10
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 10

    pextrb  eax, xmm0, 11
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 11

    pextrb  eax, xmm0, 12
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 12

    pextrb  eax, xmm0, 13
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 13

    pextrb  eax, xmm0, 14
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 14

    pextrb  eax, xmm0, 15
    add     eax, edx
    mov     bl, [eax]
    pinsrb  xmm2, ebx, 15

    ; Финальный XOR с первым ключом rk[0]
    movups  xmm1, [esi]
    pxor    xmm2, xmm1

    ; Записываем результат в result_block
    mov     eax, [ebp + 28]
    movups  [eax], xmm2

; Выход из функции
_exit:
		mov		eax,0
		pop		ebx
		pop		edi
		pop		esi
		pop		ecx
		pop		ebp
		ret
_decrypt	endp
end