main:
        push    rbp
        mov     rbp, rsp
        mov     DWORD PTR [rbp-24], 7
        cmp     DWORD PTR [rbp-24], 5
        jle     .L2
        mov     DWORD PTR [rbp-4], 1
        jmp     .L3
.L2:
        mov     DWORD PTR [rbp-4], 0
.L3:
        mov     DWORD PTR [rbp-8], 0
        mov     DWORD PTR [rbp-12], 0
        jmp     .L4
.L5:
        mov     eax, DWORD PTR [rbp-8]
        add     DWORD PTR [rbp-12], eax
        add     DWORD PTR [rbp-8], 1
.L4:
        cmp     DWORD PTR [rbp-8], 4
        jle     .L5
        mov     DWORD PTR [rbp-16], 0
        mov     DWORD PTR [rbp-20], 1
        jmp     .L6
.L7:
        mov     eax, DWORD PTR [rbp-20]
        add     DWORD PTR [rbp-16], eax
        add     DWORD PTR [rbp-20], 1
.L6:
        cmp     DWORD PTR [rbp-20], 10
        jle     .L7
        mov     edx, DWORD PTR [rbp-4]
        mov     eax, DWORD PTR [rbp-12]
        add     edx, eax
        mov     eax, DWORD PTR [rbp-16]
        add     eax, edx
        pop     rbp
        ret