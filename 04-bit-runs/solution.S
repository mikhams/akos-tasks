.intel_syntax noprefix
.text
.globl bit_runs
.type bit_runs, @function
bit_runs:
    xor eax, eax
    test rdi, rdi
    je done
    xor ecx, ecx
    mov edx, 64
loop:
    mov rsi, rdi
    and esi, 1
    test esi, esi
    je next
    test ecx, ecx
    jne next
    inc eax

next:
    mov ecx, esi
    shr rdi, 1
    dec edx
    jne loop
done:
    ret
.size bit_runs, .-bit_runs
.section .note.GNU-stack,"",@progbits
