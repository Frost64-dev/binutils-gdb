#as:
#objdump: -dr
#name: Frost64 opcodes

.*: +file format elf64-frost64


Disassembly of section \.text:

0000000000000000 <\.text>:
   0:	00 f0 f0 01 02                	add qword r1, qword r2
   5:	01 f0 f0 01 02                	adc qword r1, qword r2
   a:	02 f0 f0 01 02                	sub qword r1, qword r2
   f:	03 f0 f0 01 02                	sbb qword r1, qword r2
  14:	08 f0 f0 01 02                	or qword r1, qword r2
  19:	09 f0 f0 01 02                	nor qword r1, qword r2
  1e:	0a f0 f0 01 02                	xor qword r1, qword r2
  23:	0b f0 f0 01 02                	xnor qword r1, qword r2
  28:	0c f0 f0 01 02                	and qword r1, qword r2
  2d:	0d f0 f0 01 02                	nand qword r1, qword r2
  32:	0e f0 f0 01 02                	shl qword r1, qword r2
  37:	0f f0 f0 01 02                	shr qword r1, qword r2
  3c:	13 f0 f0 01 02                	cmp qword r1, qword r2
  41:	50 f0 f0 01 02                	mov qword r1, qword r2
  46:	3c f0 f0 01 02                	movc qword r1, qword r2
  4b:	3d f0 f0 01 02                	movnc qword r1, qword r2
  50:	3e f0 f0 01 02                	movz qword r1, qword r2
  55:	3f f0 f0 01 02                	movnz qword r1, qword r2
  5a:	40 f0 f0 01 02                	movl qword r1, qword r2
  5f:	41 f0 f0 01 02                	movle qword r1, qword r2
  64:	42 f0 f0 01 02                	movnl qword r1, qword r2
  69:	43 f0 f0 01 02                	movnle qword r1, qword r2
  6e:	44 f0 f0 01 02                	movo qword r1, qword r2
  73:	45 f0 f0 01 02                	movno qword r1, qword r2
  78:	46 f0 f0 01 02                	movs qword r1, qword r2
  7d:	47 f0 f0 01 02                	movns qword r1, qword r2
  82:	40 f0 f0 01 02                	movl qword r1, qword r2
  87:	41 f0 f0 01 02                	movle qword r1, qword r2
  8c:	42 f0 f0 01 02                	movnl qword r1, qword r2
  91:	43 f0 f0 01 02                	movnle qword r1, qword r2
  96:	04 f0 f0 f0 01 02 03          	mul qword r1, qword r2, qword r3
  9d:	05 f0 f0 f0 01 02 03          	div qword r1, qword r2, qword r3
  a4:	06 f0 f0 f0 01 02 03          	smul qword r1, qword r2, qword r3
  ab:	07 f0 f0 f0 01 02 03          	sdiv qword r1, qword r2, qword r3
  b2:	10 f0 01                      	not qword r1
  b5:	11 f0 01                      	inc qword r1
  b8:	12 f0 01                      	dec qword r1
  bb:	21 f0 01                      	call qword r1
  be:	22 f0 01                      	jmp qword r1
  c1:	23 f0 01                      	jc qword r1
  c4:	24 f0 01                      	jnc qword r1
  c7:	25 f0 01                      	jz qword r1
  ca:	26 f0 01                      	jnz qword r1
  cd:	27 f0 01                      	jl qword r1
  d0:	28 f0 01                      	jle qword r1
  d3:	29 f0 01                      	jnl qword r1
  d6:	2a f0 01                      	jnle qword r1
  d9:	2b f0 01                      	jo qword r1
  dc:	2c f0 01                      	jno qword r1
  df:	2d f0 01                      	js qword r1
  e2:	2e f0 01                      	jns qword r1
  e5:	27 f0 01                      	jl qword r1
  e8:	28 f0 01                      	jle qword r1
  eb:	29 f0 01                      	jnl qword r1
  ee:	2a f0 01                      	jnle qword r1
  f1:	30 f0 01                      	setc qword r1
  f4:	31 f0 01                      	setnc qword r1
  f7:	32 f0 01                      	setz qword r1
  fa:	33 f0 01                      	setnz qword r1
  fd:	34 f0 01                      	setl qword r1
 100:	35 f0 01                      	setle qword r1
 103:	36 f0 01                      	setnl qword r1
 106:	37 f0 01                      	setnle qword r1
 109:	38 f0 01                      	seto qword r1
 10c:	39 f0 01                      	setno qword r1
 10f:	3a f0 01                      	sets qword r1
 112:	3b f0 01                      	setns qword r1
 115:	34 f0 01                      	setl qword r1
 118:	35 f0 01                      	setle qword r1
 11b:	36 f0 01                      	setnl qword r1
 11e:	37 f0 01                      	setnle qword r1
 121:	53 f0 01                      	push qword r1
 124:	54 f0 01                      	pop qword r1
 127:	57 f0 01                      	int qword r1
 12a:	58 f0 01                      	lidt qword r1
 12d:	5c f0 01                      	enteruser qword r1
 130:	20                            	ret
 131:	51                            	nop
 132:	52                            	hlt
 133:	55                            	pusha
 134:	56                            	popa
 135:	59                            	iret
 136:	5a                            	syscall
 137:	5b                            	sysret
