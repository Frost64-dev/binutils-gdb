; Everything that can have a relocation.
	.text
	.globl	func
func:
	call	other
	jmp	.Llocal
	jnz	1f
	mov	qword r0, qword sym + 8
	mov	dword r0, dword sym
	mov	word r0, word sym
	mov	byte r0, byte sym
	mov	qword r0, qword [sym - 8]
	mov	qword r0, qword [r1 + sym]
	mov	qword r0, qword [sym + r1]
	mov	qword r0, qword [r1 * sym + 1]
	mov	qword r0, qword [r1 * 8 + sym + 1]
; The names of registers and sizes can be used in quotes.
	call	"r1"
	mov	qword r0, qword ["byte" + 4]
; A difference is relative to the start of the instruction here.
	mov	qword r0, qword sym - .
	mov	dword r0, dword sym + 2 - func
; These don't need any.
	mov	qword r0, qword 1f - func
	mov	qword r0, qword [r1 + 1f - .Llocal]
1:
.Llocal:
	ret
	.balign	8
	hlt
	.data
	.byte	sym, sym - .
	.2byte	sym, sym - .
	.4byte	sym, sym - .
	.8byte	sym, sym - .
	.quad	func, .Llocal, 1b - func
	.dword	-1
	.qword	-1
