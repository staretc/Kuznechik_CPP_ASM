public	_encrypt
.586
.xmm
.model flat
.data

i				dd		?
j				dd		?

.code
_encrypt proc
		push	ebp
		mov		ebp,esp
		push	ecx
		push	esi
		push	edi
		push	ebx

; Все вошедшие параметры хранятся в ebp
; +8 - block, +12 - r_keys, +16 - L_table_precalc, +20 - result_block

    mov     eax, [ebp + 8]          ; eax = указатель на block
    movups  xmm0, [eax]             ; xmm0 = plaintext блок

    mov     esi, [ebp + 12]         ; esi = указатель на r_keys

    mov     edx, [ebp + 16]         ; edx = указатель на L_table_precalc
    mov     ecx, edx                ; ecx = сохранённая копия базового адреса (для сброса)

    xor     edi, edi                ; edi = счётчик раундов (0..8)
    mov     ebx, 1000h              ; ebx = 0x1000 = смещение на следующую строку (4096 байт)

encr_loop:
    ; Загружаем текущий round key
    movups  xmm1, [esi]
    pxor    xmm0, xmm1              ; xmm0 ^= round_key (по всем 16 байтам)

    ; Обрабатываем каждый байт блока (0..15)
    ; Будем переиспользовать xmm2 как аккумулятор результата
    xor     eax, eax                ; очищаем eax для извлечения байт

    ; Байт 0
    pextrb  eax, xmm0, 0
    shl     eax, 4                  ; *16
    add     eax, edx
    movups  xmm2, [eax]             ; xmm2 = таблица[byte0]

    ; Байт 1
    add     edx, ebx                ; edx += 4096
    pextrb  eax, xmm0, 1
    shl     eax, 4
    add     eax, edx
    movups  xmm3, [eax]
    pxor    xmm2, xmm3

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
    movups  xmm0, xmm2              ; xmm0 = новый промежуточный блок
    mov     edx, ecx                ; восстанавливаем базовый адрес таблицы

    inc     edi                     ; edi++
    cmp     edi, 9
    jl      encr_loop

    ; Финальный раунд (10-й ключ, только XOR)
    movups  xmm1, [esi]
    pxor    xmm0, xmm1

    ; Записываем результат в result_block
    mov     eax, [ebp + 20]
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
_encrypt	endp
end