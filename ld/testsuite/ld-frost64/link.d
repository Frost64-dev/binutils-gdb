#source: link.s
#source: link2.s
#as:
#ld: -Ttext=0xf0000000 -Tdata=0xf0010000
#objdump: -d
#name: Frost64 linking

.*: +file format elf64-frost64


Disassembly of section \.text:

00000000f0000000 <_start>:
    f0000000:	21 f1 73 00 00 f0 00 00 00 00 	call qword f0000073 <func>
    f000000a:	50 f0 f1 00 1c 00 01 f0 00 00 	mov qword r0, qword 0xf001001c
    f0000014:	00 00 *
    f0000016:	50 a0 a1 00 14 00 01 f0       	mov dword r0, dword 0xf0010014
    f000001e:	50 50 51 00 12 00             	mov word r0, word 0x12
    f0000024:	50 00 01 00 12                	mov byte r0, byte 0x12
    f0000029:	50 f0 f3 00 14 00 01 f0 00 00 	mov qword r0, qword \[0xf0010014\]
    f0000033:	00 00 *
    f0000035:	50 f0 f5 00 01 14 00 01 f0 00 	mov qword r0, qword \[r1 \+ 0xf0010014\]
    f000003f:	00 00 00 *
    f0000042:	50 f0 3d 03 00 01 08 14 00 01 	mov qword r0, qword \[r1 \* 0x8 \+ 0xf0010014\]
    f000004c:	f0 00 00 00 00 *
    f0000051:	50 f0 f1 00 c3 ff 00 00 00 00 	mov qword r0, qword 0xffc3
    f000005b:	00 00 *
    f000005d:	50 f0 f1 00 00 00 00 00 00 00 	mov qword r0, qword 0x0
    f0000067:	00 00 *
    f0000069:	22 f1 69 00 00 f0 00 00 00 00 	jmp qword f0000069 <_start\+0x69>

00000000f0000073 <func>:
    f0000073:	22 f1 00 00 00 f0 00 00 00 00 	jmp qword f0000000 <_start>
