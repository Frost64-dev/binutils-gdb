; Every instruction, with all of the names of it.
	.text
	.irp name, add, adc, sub, sbb, or, nor, xor, xnor, and, nand, shl, shr, cmp, mov, movc, movnc, movz, movnz, movl, movle, movnl, movnle, movo, movno, movs, movns, movnge, movng, movge, movg
	\name	qword r1, qword r2
	.endr
	.irp name, mul, div, smul, sdiv
	\name	qword r1, qword r2, qword r3
	.endr
	.irp name, not, inc, dec, call, jmp, jc, jnc, jz, jnz, jl, jle, jnl, jnle, jo, jno, js, jns, jnge, jng, jge, jg, setc, setnc, setz, setnz, setl, setle, setnl, setnle, seto, setno, sets, setns, setnge, setng, setge, setg, push, pop, int, lidt, enteruser
	\name	qword r1
	.endr
	.irp name, ret, nop, hlt, pusha, popa, iret, syscall, sysret
	\name
	.endr
