	.text
	mov	r0, r1 + 4
	mov	[r0 + r1 + 4], 1
	mov	[r0 + r1 * 2 + 4], 1
	mov	[4 - r0 - r1], 1
	mov	[-r0], 1
	mov	[], 1
	mov	[r0
	mov	[r0] + 4, r1
	mov	5, r0
	mov	r0
	mov	r0,
	mov	r0, r1, r2
	ret	r0
	frob	r0
	mov	byte r0, 256
	mov	byte r0, -129
	mov	r0, 0x10000000000000000
	mov	r0, 1.5
