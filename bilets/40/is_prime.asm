section .text
global is_prime

is_prime:
    mov esi, eax          ; esi = n

    cmp esi, 2
    jl  .not_prime
    je  .prime

    test esi, 1
    jz  .not_prime        ; чётное (кроме 2)

    mov ebx, 3            ; i = 3

.loop:
    ; проверяем i*i > n
    mov eax, ebx
    imul eax, ebx         ; eax = i*i
    cmp eax, esi
    jg  .prime            ; если i*i > n => простое

    ; проверяем n % i == 0
    mov eax, esi          ; eax = n
    xor edx, edx
    div ebx               ; edx = n % i
    test edx, edx
    jz  .not_prime

    add ebx, 2            ; i += 2 (только нечётные)
    jmp .loop

.prime:
    mov eax, 1
    jmp .done

.not_prime:
    mov eax, 0

.done:
    ret