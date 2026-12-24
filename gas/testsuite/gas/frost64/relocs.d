#as:
#objdump: -drs -j .text -j .data
#name: Frost64 relocations

.*: +file format elf64-frost64

Contents of section \.text:
 0000 21f10000 00000000 000022f1 00000000  !\.\.\.\.\.\.\.\.\."\.\.\.\.\.
 0010 00000000 26f10000 00000000 000050f0  \.\.\.\.&\.\.\.\.\.\.\.\.\.P\.
 0020 f1000000 00000000 000050a0 a1000000  \.\.\.\.\.\.\.\.\.\.P\.\.\.\.\.
 0030 00005050 51000000 50000100 0050f0f3  \.\.PPQ\.\.\.P\.\.\.\.P\.\.
 0040 00000000 00000000 0050f0f5 00010000  \.\.\.\.\.\.\.\.\.P\.\.\.\.\.\.
 0050 00000000 000050f0 f6000000 00000000  \.\.\.\.\.\.P\.\.\.\.\.\.\.\.\.
 0060 00008150 f0fd0000 01000000 00000000  \.\.\.P\.\.\.\.\.\.\.\.\.\.\.\.
 0070 000150f0 3d030001 08000000 00000000  \.\.P\.=\.\.\.\.\.\.\.\.\.\.\.
 0080 0021f100 00000000 00000050 f0f30000  \.!\.\.\.\.\.\.\.\.\.P\.\.\.\.
 0090 00000000 00000050 f0f10000 00000000  \.\.\.\.\.\.\.P\.\.\.\.\.\.\.\.
 00a0 00000050 a0a10000 00000050 f0f100c4  \.\.\.P\.\.\.\.\.\.\.P\.\.\.\.
 00b0 00000000 00000050 f0f50001 00000000  \.\.\.\.\.\.\.P\.\.\.\.\.\.\.\.
 00c0 00000000 20515151 52                 \.\.\.\. QQQR *
Contents of section \.data:
 0000 00000000 00000000 00000000 00000000  \.\.\.\.\.\.\.\.\.\.\.\.\.\.\.\.
 0010 00000000 00000000 00000000 00000000  \.\.\.\.\.\.\.\.\.\.\.\.\.\.\.\.
 0020 00000000 00000000 00000000 0000c400  \.\.\.\.\.\.\.\.\.\.\.\.\.\.\.\.
 0030 00000000 0000ffff ffffffff ffffffff  \.\.\.\.\.\.\.\.\.\.\.\.\.\.\.\.
 0040 ffff                                 \.\. *

Disassembly of section \.text:

0000000000000000 <func>:
   0:	21 f1 00 00 00 00 00 00 00 00 	call qword 0 <func>
			2: R_FROST64_64	other
   a:	22 f1 00 00 00 00 00 00 00 00 	jmp qword 0 <func>
			c: R_FROST64_64	\.text\+0xc4
  14:	26 f1 00 00 00 00 00 00 00 00 	jnz qword 0 <func>
			16: R_FROST64_64	\.text\+0xc4
  1e:	50 f0 f1 00 00 00 00 00 00 00 	mov qword r0, qword 0x0
  28:	00 00 *
			22: R_FROST64_64	sym\+0x8
  2a:	50 a0 a1 00 00 00 00 00       	mov dword r0, dword 0x0
			2e: R_FROST64_32	sym
  32:	50 50 51 00 00 00             	mov word r0, word 0x0
			36: R_FROST64_16	sym
  38:	50 00 01 00 00                	mov byte r0, byte 0x0
			3c: R_FROST64_8	sym
  3d:	50 f0 f3 00 00 00 00 00 00 00 	mov qword r0, qword \[0x0\]
  47:	00 00 *
			41: R_FROST64_64	sym-0x8
  49:	50 f0 f5 00 01 00 00 00 00 00 	mov qword r0, qword \[r1 \+ 0x0\]
  53:	00 00 00 *
			4e: R_FROST64_64	sym
  56:	50 f0 f6 00 00 00 00 00 00 00 	mov qword r0, qword \[0x0 \+ r1\]
  60:	00 00 81 *
			5a: R_FROST64_64	sym
  63:	50 f0 fd 00 00 01 00 00 00 00 	mov qword r0, qword \[r1 \* 0x0 \+ 0x1\]
  6d:	00 00 00 00 01 *
			69: R_FROST64_64	sym
  72:	50 f0 3d 03 00 01 08 00 00 00 	mov qword r0, qword \[r1 \* 0x8 \+ 0x0\]
  7c:	00 00 00 00 00 *
			79: R_FROST64_64	sym\+0x1
  81:	21 f1 00 00 00 00 00 00 00 00 	call qword 0 <func>
			83: R_FROST64_64	r1
  8b:	50 f0 f3 00 00 00 00 00 00 00 	mov qword r0, qword \[0x0\]
  95:	00 00 *
			8f: R_FROST64_64	byte\+0x4
  97:	50 f0 f1 00 00 00 00 00 00 00 	mov qword r0, qword 0x0
  a1:	00 00 *
			9b: R_FROST64_PC64	sym\+0x4
  a3:	50 a0 a1 00 00 00 00 00       	mov dword r0, dword 0x0
			a7: R_FROST64_PC32	sym\+0xa9
  ab:	50 f0 f1 00 c4 00 00 00 00 00 	mov qword r0, qword 0xc4
  b5:	00 00 *
  b7:	50 f0 f5 00 01 00 00 00 00 00 	mov qword r0, qword \[r1 \+ 0x0\]
  c1:	00 00 00 *
  c4:	20                            	ret
  c5:	51                            	nop
  c6:	51                            	nop
  c7:	51                            	nop
  c8:	52                            	hlt

Disassembly of section \.data:

0000000000000000 <\.data>:
	\.\.\.
			0: R_FROST64_8	sym
			1: R_FROST64_PC8	sym
			2: R_FROST64_16	sym
			4: R_FROST64_PC16	sym
			6: R_FROST64_32	sym
			a: R_FROST64_PC32	sym
			e: R_FROST64_64	sym
			16: R_FROST64_PC64	sym
			1e: R_FROST64_64	func
			26: R_FROST64_64	\.text\+0xc4
  2c:	00 00 c4 00 00 00             	add byte r0, byte \[r0 - r0\]
  32:	00                            	\.byte	0x00
  33:	00                            	\.byte	0x00
  34:	00                            	\.byte	0x00
  35:	00                            	\.byte	0x00
  36:	ff                            	\.byte	0xff
  37:	ff                            	\.byte	0xff
  38:	ff                            	\.byte	0xff
  39:	ff                            	\.byte	0xff
  3a:	ff                            	\.byte	0xff
  3b:	ff                            	\.byte	0xff
  3c:	ff                            	\.byte	0xff
  3d:	ff                            	\.byte	0xff
  3e:	ff                            	\.byte	0xff
  3f:	ff                            	\.byte	0xff
  40:	ff                            	\.byte	0xff
  41:	ff                            	\.byte	0xff
