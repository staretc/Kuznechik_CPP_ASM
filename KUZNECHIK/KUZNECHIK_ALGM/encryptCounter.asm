public	_encryptCounter
.586
.xmm
.model flat
.data

i				dd		?
j				dd		?

.code
_encryptCounter proc
		push	ebp
		mov		ebp,esp
		push	ecx
		push	esi
		push	edi
		push	ebx

; Все вошедшие параметры хранятся в ebp
; +8 - nonce, +12 - block, +16 - r_keys, +20 - L_table_precalc, +24 - result_block

    ; Загружаем nonce в xmm0 (это будет наш счётчик)
    mov     eax, [ebp + 8]
    movups  xmm0, [eax]

    ; Загружаем plaintext в xmm5 (для финального XOR)
    mov     eax, [ebp + 12]
    movups  xmm5, [eax]

    ; Загружаем r_keys
    mov     esi, [ebp + 16]

    ; Загружаем L_table_precalc
    mov     edx, [ebp + 20]
    mov     ecx, edx                ; ecx = сохранённая копия базы

    xor     edi, edi                ; edi = счётчик раундов (0..8)
    mov     ebx, 1000h              ; ebx = 0x1000 = смещение на следующую "строку"

encrCounter_loop:
    ; XOR с текущим round key
    movups  xmm1, [esi]
    pxor    xmm0, xmm1

    ; Обрабатываем 16 байт — как и раньше
    xor     eax, eax                ; очищаем eax для pextrb

    ; Байт 0
    pextrb  eax, xmm0, 0    ; извлекаем первый байт гаммы
    shl     eax, 4          ; сдвигаем на 4 бита влево
    add     eax, edx        ;
    movups  xmm2, [eax]     ; извлекаем значение из L_table_precalc

    ; Байт 1
    add     edx, ebx
    pextrb  eax, xmm0, 1    ; извлекаем второй байт гаммы
    shl     eax, 4          ; сдвигаем на 4 бита влево
    add     eax, edx        ; 
    movups  xmm3, [eax]     ; извлекаем значение из L_table_precalc
    pxor    xmm2, xmm3      ; XORим его с предыдущим значением из L_table_precalc

    ; Байт 2
    add     edx, ebx
    pextrb  eax, xmm0, 2
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 3
    add     edx, ebx
    pextrb  eax, xmm0, 3
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 4
    add     edx, ebx
    pextrb  eax, xmm0, 4
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 5
    add     edx, ebx
    pextrb  eax, xmm0, 5
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 6
    add     edx, ebx
    pextrb  eax, xmm0, 6
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 7
    add     edx, ebx
    pextrb  eax, xmm0, 7
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 8
    add     edx, ebx
    pextrb  eax, xmm0, 8
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 9
    add     edx, ebx
    pextrb  eax, xmm0, 9
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 10
    add     edx, ebx
    pextrb  eax, xmm0, 10
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 11
    add     edx, ebx
    pextrb  eax, xmm0, 11
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 12
    add     edx, ebx
    pextrb  eax, xmm0, 12
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 13
    add     edx, ebx
    pextrb  eax, xmm0, 13
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 14
    add     edx, ebx
    pextrb  eax, xmm0, 14
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Байт 15
    add     edx, ebx
    pextrb  eax, xmm0, 15
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

    ; Переход к следующему раунду
    add     esi, 16                 ; следующий round key
    movups  xmm0, xmm2              ; xmm0 = новый счётчик после раунда
    mov     edx, ecx                ; сброс edx на начало таблицы

    inc     edi
    cmp     edi, 9
    jl      encrCounter_loop

    ; Финальный (10-й) XOR с последним ключом
    movups  xmm1, [esi]
    pxor    xmm0, xmm1              ; xmm0 = зашифрованный счётчик (keystream)

    ; Финальный XOR с plaintext
    pxor    xmm0, xmm5              ; xmm0 = ciphertext

    ; Записываем результат в result_block
    mov     eax, [ebp + 24]
    movups  [eax], xmm0

; Выход из функции
_exit:
		mov		eax,0
		pop		ebx
		pop		edi
		pop		esi
		pop		ecx
		pop		ebp
		ret
_encryptCounter	endp
end