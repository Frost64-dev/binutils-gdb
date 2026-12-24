/* Frost64 opcode table.
   Copyright (C) 2025-2026 Free Software Foundation, Inc.

   This file is part of the GNU opcodes library.

   This library is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3, or (at your option)
   any later version.

   It is distributed in the hope that it will be useful, but WITHOUT
   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
   or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
   License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#include "sysdep.h"
#include "opcode/frost64.h"

const struct frost64_opcode frost64_opcodes[] =
{
  /* Name, opcode, operands, written, flags.  */
  { "add", 0x00, 2, 1, 0 },
  { "adc", 0x01, 2, 1, 0 },
  { "sub", 0x02, 2, 1, 0 },
  { "sbb", 0x03, 2, 1, 0 },
  { "mul", 0x04, 3, 2, 0 },
  { "div", 0x05, 3, 2, 0 },
  { "smul", 0x06, 3, 2, 0 },
  { "sdiv", 0x07, 3, 2, 0 },
  { "or", 0x08, 2, 1, 0 },
  { "nor", 0x09, 2, 1, 0 },
  { "xor", 0x0a, 2, 1, 0 },
  { "xnor", 0x0b, 2, 1, 0 },
  { "and", 0x0c, 2, 1, 0 },
  { "nand", 0x0d, 2, 1, 0 },
  { "shl", 0x0e, 2, 1, 0 },
  { "shr", 0x0f, 2, 1, 0 },
  { "not", 0x10, 1, 1, 0 },
  { "inc", 0x11, 1, 1, 0 },
  { "dec", 0x12, 1, 1, 0 },
  { "cmp", 0x13, 2, 0, 0 },

  /* Control flow.  */
  { "ret", 0x20, 0, 0, FROST64_JUMP },
  { "call", 0x21, 1, 0, FROST64_CALL },
  { "jmp", 0x22, 1, 0, FROST64_JUMP },
  { "jc", 0x23, 1, 0, FROST64_COND_JUMP },
  { "jnc", 0x24, 1, 0, FROST64_COND_JUMP },
  { "jz", 0x25, 1, 0, FROST64_COND_JUMP },
  { "jnz", 0x26, 1, 0, FROST64_COND_JUMP },
  { "jl", 0x27, 1, 0, FROST64_COND_JUMP },
  { "jle", 0x28, 1, 0, FROST64_COND_JUMP },
  { "jnl", 0x29, 1, 0, FROST64_COND_JUMP },
  { "jnle", 0x2a, 1, 0, FROST64_COND_JUMP },
  { "jo", 0x2b, 1, 0, FROST64_COND_JUMP },
  { "jno", 0x2c, 1, 0, FROST64_COND_JUMP },
  { "js", 0x2d, 1, 0, FROST64_COND_JUMP },
  { "jns", 0x2e, 1, 0, FROST64_COND_JUMP },
  { "jnge", 0x27, 1, 0, FROST64_COND_JUMP | FROST64_ALIAS },
  { "jng", 0x28, 1, 0, FROST64_COND_JUMP | FROST64_ALIAS },
  { "jge", 0x29, 1, 0, FROST64_COND_JUMP | FROST64_ALIAS },
  { "jg", 0x2a, 1, 0, FROST64_COND_JUMP | FROST64_ALIAS },

  /* Conditionals.  */
  { "setc", 0x30, 1, 1, 0 },
  { "setnc", 0x31, 1, 1, 0 },
  { "setz", 0x32, 1, 1, 0 },
  { "setnz", 0x33, 1, 1, 0 },
  { "setl", 0x34, 1, 1, 0 },
  { "setle", 0x35, 1, 1, 0 },
  { "setnl", 0x36, 1, 1, 0 },
  { "setnle", 0x37, 1, 1, 0 },
  { "seto", 0x38, 1, 1, 0 },
  { "setno", 0x39, 1, 1, 0 },
  { "sets", 0x3a, 1, 1, 0 },
  { "setns", 0x3b, 1, 1, 0 },
  { "movc", 0x3c, 2, 1, 0 },
  { "movnc", 0x3d, 2, 1, 0 },
  { "movz", 0x3e, 2, 1, 0 },
  { "movnz", 0x3f, 2, 1, 0 },
  { "movl", 0x40, 2, 1, 0 },
  { "movle", 0x41, 2, 1, 0 },
  { "movnl", 0x42, 2, 1, 0 },
  { "movnle", 0x43, 2, 1, 0 },
  { "movo", 0x44, 2, 1, 0 },
  { "movno", 0x45, 2, 1, 0 },
  { "movs", 0x46, 2, 1, 0 },
  { "movns", 0x47, 2, 1, 0 },
  { "setnge", 0x34, 1, 1, FROST64_ALIAS },
  { "setng", 0x35, 1, 1, FROST64_ALIAS },
  { "setge", 0x36, 1, 1, FROST64_ALIAS },
  { "setg", 0x37, 1, 1, FROST64_ALIAS },
  { "movnge", 0x40, 2, 1, FROST64_ALIAS },
  { "movng", 0x41, 2, 1, FROST64_ALIAS },
  { "movge", 0x42, 2, 1, FROST64_ALIAS },
  { "movg", 0x43, 2, 1, FROST64_ALIAS },

  /* Other.  */
  { "mov", 0x50, 2, 1, 0 },
  { "nop", 0x51, 0, 0, 0 },
  { "hlt", 0x52, 0, 0, 0 },
  { "push", 0x53, 1, 0, 0 },
  { "pop", 0x54, 1, 1, 0 },
  { "pusha", 0x55, 0, 0, 0 },
  { "popa", 0x56, 0, 0, 0 },
  { "int", 0x57, 1, 0, 0 },
  { "lidt", 0x58, 1, 0, 0 },
  { "iret", 0x59, 0, 0, FROST64_JUMP },
  { "syscall", 0x5a, 0, 0, 0 },
  { "sysret", 0x5b, 0, 0, FROST64_JUMP },
  { "enteruser", 0x5c, 1, 0, FROST64_JUMP },

  { NULL, 0, 0, 0, 0 }
};

/* The top 4 bits are the kind of register.  */

const struct frost64_reg frost64_regs[] =
{
  { "r0", 0x00 },
  { "r1", 0x01 },
  { "r2", 0x02 },
  { "r3", 0x03 },
  { "r4", 0x04 },
  { "r5", 0x05 },
  { "r6", 0x06 },
  { "r7", 0x07 },
  { "r8", 0x08 },
  { "r9", 0x09 },
  { "r10", 0x0a },
  { "r11", 0x0b },
  { "r12", 0x0c },
  { "r13", 0x0d },
  { "r14", 0x0e },
  { "r15", 0x0f },
  { "scp", 0x10 },
  { "sbp", 0x11 },
  { "stp", 0x12 },
  { "cr0", 0x20 },
  { "cr1", 0x21 },
  { "cr2", 0x22 },
  { "cr3", 0x23 },
  { "cr4", 0x24 },
  { "cr5", 0x25 },
  { "cr6", 0x26 },
  { "cr7", 0x27 },
  { "sts", 0x28 },
  { "ip", 0x29 },
  { NULL, 0 }
};

const char *const frost64_size_names[4] = { "byte", "word", "dword", "qword" };
