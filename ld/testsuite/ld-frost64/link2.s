	.text
	.globl	func
func:
	jmp	_start
	.data
	.globl	data
data:
	.quad	_start
	.long	_start - ., data
	.2byte	small, small2 - .
	.byte	small, small2 - .
	.globl	small
	.set	small, 0x12
	.set	small2, data + 4
