.section .text.start 
.global _start

_start:
   
    la sp, _stack_top   
    call main

_hang:
    j _hang
