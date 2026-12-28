.syntax unified
.arm
.section .start,"ax"
.global _start
_start:
 b boot
 .space 188
boot:
 mov r0, #0x12
 orr r0,r0,#0xc0
 msr cpsr_c, r0
 ldr sp, =0x03007fa0
 mov r0, #0xdf
 msr cpsr_c, r0
 ldr sp, =0x03007d00
 ldr r0, =__bss
 ldr r1, =__end
 mov r2, #0
zero:
 cmp r0,r1
 strlo r2,[r0],#4
 blo zero
 ldr r0, =main
 bx r0
 .align 2
 .ltorg
.ascii "SRAM_V113"
.align 2
