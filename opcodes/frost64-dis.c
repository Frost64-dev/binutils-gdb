/* Frost64 disassembler.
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
#include <errno.h>
#include "disassemble.h"
#include "libiberty.h"
#include "opcode/frost64.h"

/* Reads an instruction.  This goes a few bytes at a time, as the size isn't
   known in advance, and the end of the section might be right after it.  */

struct frost64_reader
{
  disassemble_info *info;
  bfd_vma addr;
};

static bool
frost64_read (struct frost64_reader *reader, unsigned int size,
	      uint64_t *value)
{
  bfd_byte bytes[8];

  if (reader->info->read_memory_func (reader->addr, bytes, size,
				      reader->info) != 0)
    return false;
  reader->addr += size;
  *value = bfd_get_bits (bytes, size * 8, false);
  return true;
}

/* One register or immediate in an operand.  */

struct frost64_part
{
  const char *reg;		/* NULL for an immediate.  */
  bool subtract;		/* If the register is subtracted.  */
  uint64_t imm;
};

struct frost64_operand
{
  enum frost64_operand_type type;
  enum frost64_size size;
  enum frost64_size imm_sizes[2];
  unsigned int count;
  struct frost64_part parts[3];
};

/* What the parts of each type are: a register, a register with a sign, or an
   immediate.  */

static const char *const frost64_type_parts[] =
{
  "r", "i", "r", "i", "rs", "ri", "is", "ii",
  "rr", "ri", "rrs", "rri", "ris", "rii"
};

static bool
frost64_read_info (struct frost64_reader *reader, struct frost64_operand *op)
{
  uint64_t info;

  if (!frost64_read (reader, 1, &info)
      || FROST64_INFO_TYPE (info) >= ARRAY_SIZE (frost64_type_parts))
    return false;
  op->type = FROST64_INFO_TYPE (info);
  op->size = FROST64_INFO_SIZE (info);
  op->imm_sizes[0] = FROST64_INFO_IMM_SIZE (info);
  if (op->type == FROST64_IMM)
    op->imm_sizes[0] = op->size;
  else if (op->type == FROST64_MEM_IMM)
    op->imm_sizes[0] = FROST64_QWORD;
  else if (FROST64_HAS_2_IMMS (op->type))
    {
      if (!frost64_read (reader, 1, &info) || info > 3)
	return false;
      op->imm_sizes[1] = info;
    }
  return true;
}

static bool
frost64_read_data (struct frost64_reader *reader, struct frost64_operand *op)
{
  const char *kind = frost64_type_parts[op->type];
  unsigned int imms = 0;

  for (op->count = 0; kind[op->count] != 0; op->count++)
    {
      struct frost64_part *part = &op->parts[op->count];
      uint64_t value;

      if (kind[op->count] == 'i')
	{
	  unsigned int size = 1 << op->imm_sizes[imms++];

	  if (!frost64_read (reader, size, &part->imm))
	    return false;
	  part->reg = NULL;
	  if (op->type != FROST64_IMM && size < 8)
	    {
	      uint64_t sign = (uint64_t) 1 << (size * 8 - 1);
	      part->imm = (part->imm ^ sign) - sign;
	    }
	  continue;
	}

      if (!frost64_read (reader, 1, &value))
	return false;
      if (kind[op->count] == 's')
	{
	  part->subtract = (value & FROST64_REG_ADD) == 0;
	  value &= ~(uint64_t) FROST64_REG_ADD;
	}

      const struct frost64_reg *reg = frost64_regs;
      while (reg->name != NULL && reg->number != value)
	reg++;
      if (reg->name == NULL)
	return false;
      part->reg = reg->name;
    }
  return true;
}

static void
frost64_print_operand (const struct frost64_operand *op, bool target,
		       disassemble_info *info)
{
  fprintf_styled_ftype print = info->fprintf_styled_func;
  void *stream = info->stream;
  const struct frost64_part *parts = op->parts;

  print (stream, dis_style_sub_mnemonic, "%s", frost64_size_names[op->size]);
  print (stream, dis_style_text, " ");

  if (op->type == FROST64_REG)
    {
      print (stream, dis_style_register, "%s", parts[0].reg);
      return;
    }
  if (op->type == FROST64_IMM)
    {
      if (target)
	info->print_address_func (parts[0].imm, info);
      else
	print (stream, dis_style_immediate, "0x%" PRIx64, parts[0].imm);
      return;
    }

  print (stream, dis_style_text, "[");
  for (unsigned int i = 0; i < op->count; i++)
    {
      bool negative = parts[i].reg == NULL && (int64_t) parts[i].imm < 0;

      /* A 64-bit value is probably an address, not something negative.  */
      if (op->type == FROST64_MEM_IMM)
	negative = false;

      if (i == 1 && op->type >= FROST64_MEM_SCALED_REG)
	print (stream, dis_style_text, " * %s", negative ? "-" : "");
      else if (i != 0)
	print (stream, dis_style_text, " %c ",
	       negative || (parts[i].reg != NULL && parts[i].subtract)
	       ? '-' : '+');
      else if (negative)
	print (stream, dis_style_text, "-");

      if (parts[i].reg != NULL)
	print (stream, dis_style_register, "%s", parts[i].reg);
      else
	print (stream, op->type == FROST64_MEM_IMM ? dis_style_address
	       : dis_style_address_offset, "0x%" PRIx64,
	       negative ? -parts[i].imm : parts[i].imm);
    }
  print (stream, dis_style_text, "]");
}

/* Read and print the instruction at PC, and return the size of it.  Anything
   that isn't a valid instruction is printed as a single byte.  */

int
print_insn_frost64 (bfd_vma pc, disassemble_info *info)
{
  struct frost64_reader reader = { info, pc };
  struct frost64_operand ops[FROST64_MAX_OPERANDS] = { 0 };
  const struct frost64_opcode *opcode;
  uint64_t byte;
  bool valid;

  info->bytes_per_line = 10;
  info->insn_info_valid = 1;
  info->insn_type = dis_nonbranch;
  info->branch_delay_insns = 0;
  info->data_size = 0;
  info->target = 0;
  info->target2 = 0;

  if (!frost64_read (&reader, 1, &byte))
    {
      info->memory_error_func (EIO, pc, info);
      return -1;
    }

  /* The first of the names is always the right one.  */
  for (opcode = frost64_opcodes; opcode->name != NULL; opcode++)
    if (opcode->opcode == byte)
      break;

  valid = opcode->name != NULL;
  for (unsigned int i = 0; valid && i < opcode->operands; i++)
    valid = (frost64_read_info (&reader, &ops[i])
	     && (ops[i].type != FROST64_IMM || i >= opcode->written));
  for (unsigned int i = 0; valid && i < opcode->operands; i++)
    valid = frost64_read_data (&reader, &ops[i]);
  if (!valid)
    {
      info->insn_type = dis_noninsn;
      info->fprintf_styled_func (info->stream, dis_style_assembler_directive,
				 ".byte");
      info->fprintf_styled_func (info->stream, dis_style_text, "\t");
      info->fprintf_styled_func (info->stream, dis_style_immediate,
				 "0x%02x", (unsigned int) byte);
      return 1;
    }

  bool target = (opcode->flags & (FROST64_JUMP | FROST64_COND_JUMP
				  | FROST64_CALL)) != 0;
  if (opcode->flags & FROST64_JUMP)
    info->insn_type = dis_branch;
  else if (opcode->flags & FROST64_COND_JUMP)
    info->insn_type = dis_condbranch;
  else if (opcode->flags & FROST64_CALL)
    info->insn_type = dis_jsr;
  if (target && opcode->operands != 0 && ops[0].type == FROST64_IMM)
    info->target = ops[0].parts[0].imm;

  info->fprintf_styled_func (info->stream, dis_style_mnemonic, "%s",
			     opcode->name);
  for (unsigned int i = 0; i < opcode->operands; i++)
    {
      info->fprintf_styled_func (info->stream, dis_style_text,
				 i == 0 ? " " : ", ");
      frost64_print_operand (&ops[i], target, info);
    }
  return reader.addr - pc;
}
