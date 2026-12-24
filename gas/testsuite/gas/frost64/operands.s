; Every type of operand, and the sizes of immediates in them.
	.text
	mov	qword r0, qword r15
	mov	qword scp, qword sbp
	mov	qword cr7, qword stp
	mov	qword r0, qword sts
	mov	qword r0, qword ip
	mov	byte r1, byte 0xff
	mov	word r1, word -2
	mov	dword r1, dword 0x12345678
	mov	qword r1, qword 0x123456789abcdef0
	mov	byte r1, byte [0xF0000000]
	mov	byte r1, byte [r2]
	mov	byte r1, byte [r2 + r3]
	mov	byte r1, byte [r2 - r3]
	mov	byte r1, byte [r2 + 127]
	mov	byte r1, byte [r2 + 128]
	mov	byte r1, byte [r2 - 32769]
	mov	byte r1, byte [r2 + 0x80000000]
	mov	byte r1, byte [16 + r3]
	mov	byte r1, byte [16 - r3]
	mov	byte r1, byte [r2 * r3]
	mov	byte r1, byte [r2 * 8]
	mov	byte r1, byte [r2 * r3 + r4]
	mov	byte r1, byte [r2 * r3 - r4]
	mov	byte r1, byte [r2 * r3 + 16]
	mov	byte r1, byte [r2 * 8 + r4]
	mov	byte r1, byte [r2 * 8 - r4]
	mov	byte r1, byte [r2 * 8 - 300]
; Types with 2 immediates have 2 bytes of info, which don't get combined.
	mov	qword [r1 * 8 + 1], qword [r2 * 8 + 2]
	mul	qword [r1 * 8 + 1], qword r5, qword [r2 * 8 + 2]
	mul	qword [r1 * 8 + 1], qword [r2 * 8 + 2], qword [r3 * 8 + 3]
; Other ways of writing the same things.
	MOV	R0, DWORD [SBP-4]
	mov	r0, byte [8 * r1 + 4 - 1]
	mov	r0, byte [4 + 8 * r1 - (2 - 1)]
	mov	r0, byte [-r3 + 16]
	mov	r0, byte [- 2 * 2 + r2]
; Sizes that aren't written.
	mov	r0, r1
	mov	r0, 1
	mov	[r0], 1
	add	dword r0, r1
	add	dword [r0], 1
	mul	word r0, r1, 3
	push	1
	push	byte 1
	call	r0
