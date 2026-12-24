; The first file, which uses symbols from the second one.
	.text
	.globl	_start
_start:
	call	func
	mov	qword r0, qword data + 8
	mov	dword r0, dword data
	mov	word r0, word small
	mov	byte r0, byte small
	mov	qword r0, qword [data]
	mov	qword r0, qword [r1 + data]
	mov	qword r0, qword [r1 * 8 + data]
	mov	qword r0, qword data - .
	mov	qword r0, qword weak
.Llocal:
	jmp	.Llocal
	.weak	weak
	.data
	.quad	func, .Llocal
	.long	func - .
