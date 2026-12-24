/* Frost64 instruction encoding.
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

#ifndef _OPCODE_FROST64_H
#define _OPCODE_FROST64_H

/* An instruction is an opcode byte, followed by the info of each operand in
   turn, followed by the data of each operand in turn.  All of it is little
   endian, and none of it is aligned.

   The info of an operand is 1 byte:

     bits 0-3	enum frost64_operand_type
     bits 4-5	enum frost64_size, of the operand
     bits 6-7	enum frost64_size, of the first immediate in an address

   Types with 2 immediates have a second byte:

     bits 0-1	enum frost64_size, of the second immediate
     bits 2-7	reserved, must be 0

   FROST64_REG and FROST64_IMM repeat the size of the operand in bits 6-7, and
   other types without an immediate have 0 there.  Nothing reads either.

   The data is the parts of the operand, in the order that they are written.
   Registers take a byte.  Plain immediates have the size of the operand, and
   those in an address have the size in the info, except for the address of
   FROST64_MEM_IMM, which is always 8 bytes.  Immediates in an address are
   signed.

   This is what LibArch in the Frost64 repository does.  Its internals.md
   describes a different layout that packs the info of operands with 2
   immediates together, which has never been used.  */

enum frost64_size
{
  FROST64_BYTE,
  FROST64_WORD,
  FROST64_DWORD,
  FROST64_QWORD
};

/* The types ending in _REG or _IMM have that as the last part.  */

enum frost64_operand_type
{
  FROST64_REG,
  FROST64_IMM,
  FROST64_MEM_REG,		/* [reg]  */
  FROST64_MEM_IMM,		/* [imm]  */
  FROST64_MEM_REG_REG,		/* [reg +- reg]  */
  FROST64_MEM_REG_IMM,		/* [reg + imm]  */
  FROST64_MEM_IMM_REG,		/* [imm +- reg]  */
  FROST64_MEM_IMM_IMM,		/* [imm + imm]  */
  FROST64_MEM_SCALED_REG,	/* [reg * reg]  */
  FROST64_MEM_SCALED_IMM,	/* [reg * imm]  */
  FROST64_MEM_REG_REG_REG,	/* [reg * reg +- reg]  */
  FROST64_MEM_REG_REG_IMM,	/* [reg * reg + imm]  */
  FROST64_MEM_REG_IMM_REG,	/* [reg * imm +- reg]  */
  FROST64_MEM_REG_IMM_IMM	/* [reg * imm + imm]  */
};

#define FROST64_INFO(TYPE, SIZE, IMM_SIZE) \
  ((TYPE) | (SIZE) << 4 | (IMM_SIZE) << 6)
#define FROST64_INFO_TYPE(INFO) ((INFO) & 0xf)
#define FROST64_INFO_SIZE(INFO) (((INFO) >> 4) & 3)
#define FROST64_INFO_IMM_SIZE(INFO) (((INFO) >> 6) & 3)

/* If the type has a second byte of info.  */
#define FROST64_HAS_2_IMMS(TYPE) \
  ((TYPE) == FROST64_MEM_IMM_IMM || (TYPE) == FROST64_MEM_REG_IMM_IMM)

/* Set in the byte of a register that is added in the types with a "+-", and
   clear if it is subtracted.  Always clear for any other register.  */
#define FROST64_REG_ADD 0x80

#define FROST64_OP_NOP 0x51

#define FROST64_MAX_OPERANDS 3

/* The opcode, 2 bytes of info for each operand, and at most a register and 2
   qwords of data for each.  */
#define FROST64_MAX_INSN_SIZE (1 + FROST64_MAX_OPERANDS * (2 + 1 + 8 + 8))

struct frost64_opcode
{
  const char *name;
  unsigned char opcode;
  unsigned char operands;	/* How many there are.  */
  unsigned char written;	/* How many can't be immediates.  */
  unsigned char flags;
};

#define FROST64_ALIAS 1		/* Another name for an earlier entry.  */
#define FROST64_JUMP 2
#define FROST64_COND_JUMP 4
#define FROST64_CALL 8

/* Ends with an entry without a name.  */
extern const struct frost64_opcode frost64_opcodes[];

struct frost64_reg
{
  const char *name;
  unsigned char number;
};

/* Ends with an entry without a name.  */
extern const struct frost64_reg frost64_regs[];

/* Indexed by enum frost64_size.  */
extern const char *const frost64_size_names[4];

#endif /* _OPCODE_FROST64_H */
