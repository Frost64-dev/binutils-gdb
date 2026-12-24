#as:
#objdump: -dr
#name: Frost64 operands

.*: +file format elf64-frost64


Disassembly of section \.text:

0000000000000000 <\.text>:
   0:	50 f0 f0 00 0f                	mov qword r0, qword r15
   5:	50 f0 f0 10 11                	mov qword scp, qword sbp
   a:	50 f0 f0 27 12                	mov qword cr7, qword stp
   f:	50 f0 f0 00 28                	mov qword r0, qword sts
  14:	50 f0 f0 00 29                	mov qword r0, qword ip
  19:	50 00 01 01 ff                	mov byte r1, byte 0xff
  1e:	50 50 51 01 fe ff             	mov word r1, word 0xfffe
  24:	50 a0 a1 01 78 56 34 12       	mov dword r1, dword 0x12345678
  2c:	50 f0 f1 01 f0 de bc 9a 78 56 	mov qword r1, qword 0x123456789abcdef0
  36:	34 12 *
  38:	50 00 c3 01 00 00 00 f0 00 00 	mov byte r1, byte \[0xf0000000\]
  42:	00 00 *
  44:	50 00 02 01 02                	mov byte r1, byte \[r2\]
  49:	50 00 04 01 02 83             	mov byte r1, byte \[r2 \+ r3\]
  4f:	50 00 04 01 02 03             	mov byte r1, byte \[r2 - r3\]
  55:	50 00 05 01 02 7f             	mov byte r1, byte \[r2 \+ 0x7f\]
  5b:	50 00 45 01 02 80 00          	mov byte r1, byte \[r2 \+ 0x80\]
  62:	50 00 85 01 02 ff 7f ff ff    	mov byte r1, byte \[r2 - 0x8001\]
  6b:	50 00 c5 01 02 00 00 00 80 00 	mov byte r1, byte \[r2 \+ 0x80000000\]
  75:	00 00 00 *
  78:	50 00 06 01 10 83             	mov byte r1, byte \[0x10 \+ r3\]
  7e:	50 00 06 01 10 03             	mov byte r1, byte \[0x10 - r3\]
  84:	50 00 08 01 02 03             	mov byte r1, byte \[r2 \* r3\]
  8a:	50 00 09 01 02 08             	mov byte r1, byte \[r2 \* 0x8\]
  90:	50 00 0a 01 02 03 84          	mov byte r1, byte \[r2 \* r3 \+ r4\]
  97:	50 00 0a 01 02 03 04          	mov byte r1, byte \[r2 \* r3 - r4\]
  9e:	50 00 0b 01 02 03 10          	mov byte r1, byte \[r2 \* r3 \+ 0x10\]
  a5:	50 00 0c 01 02 08 84          	mov byte r1, byte \[r2 \* 0x8 \+ r4\]
  ac:	50 00 0c 01 02 08 04          	mov byte r1, byte \[r2 \* 0x8 - r4\]
  b3:	50 00 0d 01 01 02 08 d4 fe    	mov byte r1, byte \[r2 \* 0x8 - 0x12c\]
  bc:	50 3d 00 3d 00 01 08 01 02 08 	mov qword \[r1 \* 0x8 \+ 0x1\], qword \[r2 \* 0x8 \+ 0x2\]
  c6:	02 *
  c7:	04 3d 00 f0 3d 00 01 08 01 05 	mul qword \[r1 \* 0x8 \+ 0x1\], qword r5, qword \[r2 \* 0x8 \+ 0x2\]
  d1:	02 08 02 *
  d4:	04 3d 00 3d 00 3d 00 01 08 01 	mul qword \[r1 \* 0x8 \+ 0x1\], qword \[r2 \* 0x8 \+ 0x2\], qword \[r3 \* 0x8 \+ 0x3\]
  de:	02 08 02 03 08 03 *
  e4:	50 f0 25 00 11 fc             	mov qword r0, dword \[sbp - 0x4\]
  ea:	50 f0 0d 00 00 01 08 03       	mov qword r0, byte \[r1 \* 0x8 \+ 0x3\]
  f2:	50 f0 0d 00 00 01 08 03       	mov qword r0, byte \[r1 \* 0x8 \+ 0x3\]
  fa:	50 f0 06 00 10 03             	mov qword r0, byte \[0x10 - r3\]
 100:	50 f0 06 00 fc 82             	mov qword r0, byte \[-0x4 \+ r2\]
 106:	50 f0 f0 00 01                	mov qword r0, qword r1
 10b:	50 f0 f1 00 01 00 00 00 00 00 	mov qword r0, qword 0x1
 115:	00 00 *
 117:	50 32 f1 00 01 00 00 00 00 00 	mov qword \[r0\], qword 0x1
 121:	00 00 *
 123:	00 a0 a0 00 01                	add dword r0, dword r1
 128:	00 22 a1 00 01 00 00 00       	add dword \[r0\], dword 0x1
 130:	04 50 50 51 00 01 03 00       	mul word r0, word r1, word 0x3
 138:	53 f1 01 00 00 00 00 00 00 00 	push qword 0x1
 142:	53 01 01                      	push byte 0x1
 145:	21 f0 00                      	call qword r0
