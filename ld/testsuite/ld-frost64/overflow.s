	.text
	.globl	_start
_start:
	mov	byte r0, byte sym1
	mov	word r0, word sym2
	mov	dword r0, dword sym3
; Both signed and unsigned values are fine.
	mov	byte r0, byte sym1 - 1
	mov	word r0, word sym2 - 1
	mov	dword r0, dword sym3 - 1
	mov	dword r0, dword sym1 - 0x101
	.long	sym3 - .
