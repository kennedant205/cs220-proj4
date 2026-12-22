# x86 assembly code that can be assembled into binary hack.o
# Then, you can use "R hack.o <S> <L>" to read the binary instructions from hack.o and put them into solution.txt
# restore main's rbp
mov %rsp, %rbp
add $0x110, %rbp
#change the grades
mov $0x555555559420, %rdi
mov $0, %rsi
mov $9, %rdx
add $1, %rdx
jmp .l1
.l2:
cmp $18, %esi
jl .l3
mov $100, %rdx
.l3:
movl %edx, (%rdi)
add $400, %rdi
add $1, %rsi
.l1:
cmp $24, %esi
jl .l2
mov $100, %rdx
movl %edx, (%rdi)
# return to main
mov $0x00005555555562f4, %rdi
push %rdi
ret
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
