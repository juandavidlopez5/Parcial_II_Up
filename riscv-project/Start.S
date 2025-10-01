.section .text
.global _start

_start:
    /* Configurar stack pointer al final de la RAM (0x80000000 + 128MB = 0x88000000) */
    lui sp, 0x88000
    addi sp, sp, 0

    /* Limpiar sección BSS */
    la a0, __bss_start__
    la a1, __bss_end__
bss_clear:
    beq a0, a1, bss_done
    sw zero, 0(a0)
    addi a0, a0, 4
    j bss_clear
bss_done:

    /* Llamar a main */
    jal main

    /* Bucle infinito si main retorna */
loop:
    j loop
