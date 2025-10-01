# Proyecto RISC-V en QEMU Virt

Programa RISC-V RV32im que emula GPIO y UART en la máquina virt de QEMU, permitiendo incrementar y decrementar un contador (`sw_value`) usando las teclas 'u' y 'd'.

## Requisitos
- Ubuntu con las siguientes herramientas instaladas:
  - `gcc-riscv64-unknown-elf`: Compilador para RISC-V.
  - `qemu-system-riscv32`: Emulador para ejecutar el programa.
  - `gdb-multiarch`: Depurador para RISC-V.

## Cómo compilar (make)

Genera `image.elf` y `image.bin`.

## Cómo ejecutar ( make run)

- Presiona 'u' para incrementar el contador (`sw_value`, 0-255).
- Presiona 'd' para decrementar el contador.
- Salir: Ctrl+A, luego X.
- Ejemplo de salida:


## Cómo depurar ( make debug)

Luego, en otra terminal:

cd ~/riscv-project
gdb-multiarch image.elf
target remote localhost:1234
break main
continue
