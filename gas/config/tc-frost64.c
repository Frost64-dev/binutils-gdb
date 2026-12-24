/* tc-frost64.c -- Assembler for Frost64.
   Copyright (C) 2025-2026 Free Software Foundation, Inc.

   This file is part of GAS, the GNU Assembler.

   GAS is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3, or (at your option)
   any later version.

   GAS is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with GAS; see the file COPYING.  If not, write to the Free
   Software Foundation, 51 Franklin Street - Fifth Floor, Boston, MA
   02110-1301, USA.  */

#include "as.h"
#include "safe-ctype.h"
#include "dwarf2dbg.h"
#include "opcode/frost64.h"

const char comment_chars[] = ";";
const char line_comment_chars[] = "#";
const char line_separator_chars[] = "";
const char EXP_CHARS[] = "eE";
const char FLT_CHARS[] = "fFdD";

const pseudo_typeS md_pseudo_table[] =
{
  { "dword", cons, 4 },
  { "qword", cons, 8 },
  { NULL, NULL, 0 }
};

const char md_shortopts[] = "";
const struct option md_longopts[] =
{
  { NULL, no_argument, NULL, 0 }
};
const size_t md_longopts_size = sizeof (md_longopts);

/* One register or immediate in an operand.  */

struct part
{
  bool is_reg;
  unsigned char reg;		/* How the register is encoded.  */
  enum frost64_size size;	/* The rest is for immediates.  */
  expressionS exp;
};

struct operand
{
  enum frost64_operand_type type;
  bool has_size;		/* If the size came from the source.  */
  enum frost64_size size;
  unsigned int count;
  struct part parts[3];
};

/* A part of an address that gets added or subtracted.  */

struct term
{
  char *start;
  char *end;
  bool negative;
};

static htab_t opcode_hash;
static htab_t reg_hash;

/* If an expression that is being parsed belongs to an instruction.  */
static bool in_instruction;

int
md_parse_option (int c ATTRIBUTE_UNUSED, const char *arg ATTRIBUTE_UNUSED)
{
  return 0;
}

void
md_show_usage (FILE *stream ATTRIBUTE_UNUSED)
{
}

void
md_begin (void)
{
  opcode_hash = str_htab_create ();
  for (const struct frost64_opcode *op = frost64_opcodes; op->name != NULL;
       op++)
    if (str_hash_insert (opcode_hash, op->name, op, 0) != NULL)
      as_fatal (_("duplicate %s"), op->name);

  reg_hash = str_htab_create ();
  for (const struct frost64_reg *reg = frost64_regs; reg->name != NULL; reg++)
    if (str_hash_insert (reg_hash, reg->name, reg, 0) != NULL)
      as_fatal (_("duplicate %s"), reg->name);

  bfd_set_arch_mach (stdoutput, TARGET_ARCH, bfd_mach_frost64);
}

/* Look up the name from START to END, ignoring case.  */

static const void *
find_name (htab_t table, const char *start, const char *end)
{
  char name[16];
  size_t length = end - start;

  if (length == 0 || length >= sizeof (name))
    return NULL;
  for (size_t i = 0; i < length; i++)
    name[i] = TOLOWER (start[i]);
  name[length] = 0;
  return str_hash_find (table, name);
}

static const struct frost64_reg *
find_reg (const char *start, const char *end)
{
  return find_name (reg_hash, start, end);
}

/* A register that is somewhere it can't be would otherwise become an undefined
   symbol.  Quotes allow using a symbol that has the name of a register.  */

bool
frost64_parse_name (const char *name, expressionS *exp)
{
  if (!in_instruction || name[-1] == '"'
      || find_reg (name, name + strlen (name)) == NULL)
    return false;

  as_bad (_("register %s can't be used here"), name);
  exp->X_op = O_illegal;
  return true;
}

static void
trim (char **start, char **end)
{
  while (*start < *end && is_whitespace (**start))
    ++*start;
  while (*start < *end && is_whitespace ((*end)[-1]))
    --*end;
}

/* Return the next character from P, up to END, that is in CHARS and not inside
   of quotes or brackets, or END if there isn't one.  */

static char *
find_outside (char *p, char *end, const char *chars)
{
  int depth = 0;
  bool quoted = false;

  for (; p < end; p++)
    if (quoted)
      {
	if (*p == '\\' && p + 1 < end)
	  p++;
	else if (*p == '"')
	  quoted = false;
      }
    else if (depth == 0 && strchr (chars, *p) != NULL)
      return p;
    else if (*p == '"')
      quoted = true;
    else if (*p == '(' || *p == '[')
      depth++;
    else if (*p == ')' || *p == ']')
      depth--;
  return end;
}

/* Parse an expression from START to END.  Returns false after an error.  */

static bool
parse_expression (const char *start, const char *end, expressionS *exp)
{
  char *saved = input_line_pointer;
  int errors = had_errors ();
  bool ok = true;

  /* The first space is so that frost64_parse_name can look back.  */
  char *text = XNEWVEC (char, end - start + 2);
  text[0] = ' ';
  memcpy (text + 1, start, end - start);
  text[end - start + 1] = 0;

  input_line_pointer = text + 1;
  in_instruction = true;
  expression (exp);
  in_instruction = false;
  SKIP_WHITESPACE ();

  if (had_errors () != errors)
    ok = false;
  else if (exp->X_op == O_illegal || exp->X_op == O_absent)
    {
      as_bad (_("expected an operand"));
      ok = false;
    }
  else if (*input_line_pointer != 0)
    {
      as_bad (_("junk at end of operand: `%s'"), input_line_pointer);
      ok = false;
    }
  else if (exp->X_op == O_big)
    {
      if (exp->X_add_number > 0)
	as_bad (_("number is too big for 64 bits"));
      else
	as_bad (_("floating point numbers can't be used here"));
      ok = false;
    }

  input_line_pointer = saved;
  free (text);
  return ok;
}

/* Set the size of an immediate in an address, which is signed.  */

static void
set_address_part_size (struct part *part)
{
  offsetT value = part->exp.X_add_number;

  if (part->exp.X_op != O_constant)
    part->size = FROST64_QWORD;
  else if (value == (int8_t) value)
    part->size = FROST64_BYTE;
  else if (value == (int16_t) value)
    part->size = FROST64_WORD;
  else if (value == (int32_t) value)
    part->size = FROST64_DWORD;
  else
    part->size = FROST64_QWORD;
}

static void
add_reg (struct operand *op, const struct frost64_reg *reg)
{
  struct part *part = &op->parts[op->count++];

  part->is_reg = true;
  part->reg = reg->number;
}

static bool
add_imm (struct operand *op, const char *start, const char *end)
{
  struct part *part = &op->parts[op->count++];

  part->is_reg = false;
  if (!parse_expression (start, end, &part->exp))
    return false;
  set_address_part_size (part);
  return true;
}

/* Split an address into what is added together.  */

static struct term *
split_terms (char *p, char *end, unsigned int *count)
{
  struct term *terms = XNEWVEC (struct term, end - p + 1);
  bool negative = false;

  *count = 0;
  while (true)
    {
      /* The sign of a term, which can also be missing or repeated.  */
      while (p < end && (is_whitespace (*p) || *p == '+' || *p == '-'))
	negative ^= *p++ == '-';

      struct term *term = &terms[(*count)++];
      term->start = p;
      term->negative = negative;

      /* A sign after another operator belongs to what comes after it.  */
      while (true)
	{
	  char *last;

	  p = find_outside (p, end, "+-");
	  term->end = p;
	  trim (&term->start, &term->end);
	  if (p == end || term->end == term->start)
	    break;
	  last = term->end - 1;
	  if (strchr ("*/%&|^!~<>=", *last) == NULL)
	    break;
	  p++;
	}
      if (p == end)
	return terms;
      negative = false;
    }
}

/* Parse what is between the brackets of an address.  */

static bool
parse_address (char *start, char *end, struct operand *op)
{
  const struct frost64_reg *regs[2], *subtracted = NULL;
  struct term *scaled = NULL;
  unsigned int count, reg_count = 0;
  bool imm_first = false, ok = true;
  struct term *terms = split_terms (start, end, &count);
  /* Everything that has no registers in it, which is a single immediate.  */
  char *rest = XNEWVEC (char, end - start + 4 * count);
  char *rest_end = rest;

  for (unsigned int i = 0; ok && i < count; i++)
    {
      struct term *term = &terms[i];
      const struct frost64_reg *reg = find_reg (term->start, term->end);
      char *star = find_outside (term->start, term->end, "*");

      if (term->start == term->end)
	{
	  as_bad (_("expected an operand"));
	  free (rest);
	  free (terms);
	  return false;
	}
      if (reg != NULL && term->negative)
	{
	  ok = subtracted == NULL;
	  subtracted = reg;
	}
      else if (reg != NULL)
	{
	  ok = reg_count < 2;
	  if (ok)
	    regs[reg_count++] = reg;
	}
      else
	{
	  if (star != term->end)
	    {
	      char *left = term->start, *left_end = star;
	      char *right = star + 1, *right_end = term->end;

	      trim (&left, &left_end);
	      trim (&right, &right_end);
	      if (find_reg (left, left_end) != NULL
		  || find_reg (right, right_end) != NULL)
		{
		  ok = scaled == NULL && !term->negative;
		  scaled = term;
		  continue;
		}
	    }
	  if (rest == rest_end && reg_count == 0 && subtracted == NULL
	      && scaled == NULL)
	    imm_first = true;
	  if (term->negative || rest != rest_end)
	    *rest_end++ = term->negative ? '-' : '+';
	  *rest_end++ = '(';
	  memcpy (rest_end, term->start, term->end - term->start);
	  rest_end += term->end - term->start;
	  *rest_end++ = ')';
	}
    }

  bool has_imm = rest != rest_end;
  unsigned int offsets = reg_count + (subtracted != NULL) + has_imm;

  op->count = 0;
  if (ok && scaled != NULL && offsets <= 1)
    {
      char *left = scaled->start;
      char *left_end = find_outside (left, scaled->end, "*");
      char *right = left_end + 1, *right_end = scaled->end;
      const struct frost64_reg *index;

      trim (&left, &left_end);
      trim (&right, &right_end);
      if (find_reg (left, left_end) == NULL)
	{
	  /* The hardware needs the register to be first.  */
	  char *other = left, *other_end = left_end;
	  left = right, left_end = right_end;
	  right = other, right_end = other_end;
	}
      add_reg (op, find_reg (left, left_end));
      index = find_reg (right, right_end);
      if (index != NULL)
	{
	  add_reg (op, index);
	  op->type = (offsets == 0 ? FROST64_MEM_SCALED_REG
		      : has_imm ? FROST64_MEM_REG_REG_IMM
		      : FROST64_MEM_REG_REG_REG);
	}
      else
	{
	  ok = add_imm (op, right, right_end);
	  op->type = (offsets == 0 ? FROST64_MEM_SCALED_IMM
		      : has_imm ? FROST64_MEM_REG_IMM_IMM
		      : FROST64_MEM_REG_IMM_REG);
	}
      if (ok && has_imm)
	ok = add_imm (op, rest, rest_end);
      else if (reg_count != 0)
	{
	  add_reg (op, regs[0]);
	  op->parts[op->count - 1].reg |= FROST64_REG_ADD;
	}
      else if (subtracted != NULL)
	add_reg (op, subtracted);
    }
  else if (ok && scaled == NULL && offsets == 1 && subtracted == NULL)
    {
      op->type = has_imm ? FROST64_MEM_IMM : FROST64_MEM_REG;
      if (has_imm)
	{
	  ok = add_imm (op, rest, rest_end);
	  op->parts[0].size = FROST64_QWORD;
	}
      else
	add_reg (op, regs[0]);
    }
  else if (ok && scaled == NULL && offsets == 2)
    {
      if (!has_imm)
	{
	  op->type = FROST64_MEM_REG_REG;
	  add_reg (op, regs[0]);
	}
      else if (imm_first || subtracted != NULL)
	{
	  op->type = FROST64_MEM_IMM_REG;
	  ok = add_imm (op, rest, rest_end);
	}
      else
	{
	  op->type = FROST64_MEM_REG_IMM;
	  add_reg (op, regs[0]);
	  ok = add_imm (op, rest, rest_end);
	}

      if (op->type != FROST64_MEM_REG_IMM)
	{
	  if (subtracted != NULL)
	    add_reg (op, subtracted);
	  else
	    {
	      add_reg (op, regs[reg_count - 1]);
	      op->parts[1].reg |= FROST64_REG_ADD;
	    }
	}
    }
  else
    {
      as_bad (_("there is no such addressing mode: `[%.*s]'"),
	      (int) (end - start), start);
      ok = false;
    }

  free (rest);
  free (terms);
  return ok;
}

/* Parse the operand from P to END.  PREVIOUS is the one before it, or NULL for
   the first.  */

static bool
parse_operand (char *p, char *end, const struct operand *previous,
	       struct operand *op)
{
  char *name_end;

  trim (&p, &end);
  name_end = p;
  while (name_end < end && is_part_of_name (*name_end))
    name_end++;

  /* Registers and memory are 64 bits by default, but a size at the start of an
     instruction is for all of it.  */
  op->has_size = previous != NULL && previous->has_size;
  op->size = op->has_size ? previous->size : FROST64_QWORD;
  for (int i = 0; i < 4 && name_end != end; i++)
    if ((size_t) (name_end - p) == strlen (frost64_size_names[i])
	&& strncasecmp (p, frost64_size_names[i], name_end - p) == 0)
      {
	op->has_size = true;
	op->size = i;
	p = name_end;
	trim (&p, &end);
	break;
      }

  if (p == end)
    {
      as_bad (_("expected an operand"));
      return false;
    }

  if (*p == '[')
    {
      char *close = find_outside (p + 1, end, "]");

      if (close == end)
	{
	  as_bad (_("missing ']'"));
	  return false;
	}
      if (close + 1 != end)
	{
	  as_bad (_("junk at end of operand: `%.*s'"),
		  (int) (end - close - 1), close + 1);
	  return false;
	}
      return parse_address (p + 1, close, op);
    }

  const struct frost64_reg *reg = find_reg (p, end);
  op->count = 0;
  if (reg != NULL)
    {
      op->type = FROST64_REG;
      add_reg (op, reg);
      return true;
    }

  op->type = FROST64_IMM;
  if (!add_imm (op, p, end))
    return false;
  op->parts[0].size = op->size;

  const expressionS *exp = &op->parts[0].exp;
  if (exp->X_op == O_constant && op->size != FROST64_QWORD)
    {
      int bits = 8 << op->size;
      offsetT value = exp->X_add_number;

      if (value < -((offsetT) 1 << (bits - 1)) || value >= (offsetT) 1 << bits)
	{
	  as_bad (_("%" PRId64 " doesn't fit in a %s"), (int64_t) value,
		  frost64_size_names[op->size]);
	  return false;
	}
    }
  return true;
}

/* Write PART to P, and return the end of it.  */

static char *
put_part (char *p, const struct part *part)
{
  static const bfd_reloc_code_real_type relocs[] =
    { BFD_RELOC_8, BFD_RELOC_16, BFD_RELOC_32, BFD_RELOC_64 };

  if (part->is_reg)
    {
      *p = part->reg;
      return p + 1;
    }

  int size = 1 << part->size;
  if (part->exp.X_op == O_constant)
    md_number_to_chars (p, part->exp.X_add_number, size);
  else
    {
      md_number_to_chars (p, 0, size);
      fix_new_exp (frag_now, p - frag_now->fr_literal, size, &part->exp, false,
		   relocs[part->size]);
    }
  return p + size;
}

/* Return the size of the first immediate of OP, for the info of it.  */

static enum frost64_size
info_imm_size (const struct operand *op)
{
  if (op->type == FROST64_REG)
    return op->size;
  for (unsigned int i = 0; i < op->count; i++)
    if (!op->parts[i].is_reg)
      return op->parts[i].size;
  return 0;
}

void
md_assemble (char *str)
{
  struct operand ops[FROST64_MAX_OPERANDS];
  const struct frost64_opcode *opcode;
  unsigned int count = 0;
  char *p = str, *end = str + strlen (str);

  trim (&p, &end);
  char *name = p;
  while (p < end && !is_whitespace (*p))
    p++;
  opcode = find_name (opcode_hash, name, p);
  if (opcode == NULL)
    {
      as_bad (_("unknown instruction `%.*s'"), (int) (p - name), name);
      return;
    }

  trim (&p, &end);
  while (p < end || count != 0)
    {
      char *comma = find_outside (p, end, ",");

      if (count == opcode->operands)
	{
	  as_bad (_("too many operands for `%s'"), opcode->name);
	  return;
	}
      if (!parse_operand (p, comma, count == 0 ? NULL : &ops[count - 1],
			  &ops[count]))
	return;
      if (count < opcode->written && ops[count].type == FROST64_IMM)
	{
	  as_bad (_("operand %u of `%s' can't be an immediate"), count + 1,
		  opcode->name);
	  return;
	}
      count++;
      if (comma == end)
	break;
      p = comma + 1;
    }
  if (count < opcode->operands)
    {
      as_bad (_("not enough operands for `%s'"), opcode->name);
      return;
    }

  unsigned int size = 1;
  for (unsigned int i = 0; i < count; i++)
    {
      size += 1 + FROST64_HAS_2_IMMS (ops[i].type);
      for (unsigned int j = 0; j < ops[i].count; j++)
	size += ops[i].parts[j].is_reg ? 1 : 1 << ops[i].parts[j].size;
    }

  p = frag_more (size);
  dwarf2_emit_insn (size);
  *p++ = opcode->opcode;
  for (unsigned int i = 0; i < count; i++)
    {
      *p++ = FROST64_INFO (ops[i].type, ops[i].size, info_imm_size (&ops[i]));
      if (FROST64_HAS_2_IMMS (ops[i].type))
	*p++ = ops[i].parts[ops[i].count - 1].size;
    }
  for (unsigned int i = 0; i < count; i++)
    for (unsigned int j = 0; j < ops[i].count; j++)
      p = put_part (p, &ops[i].parts[j]);
}

const char *
md_atof (int type, char *lit, int *size)
{
  return ieee_md_atof (type, lit, size, false);
}

long
md_pcrel_from (fixS *fix)
{
  return fix->fx_frag->fr_address + fix->fx_where;
}

void
md_apply_fix (fixS *fix, valueT *value, segT segment ATTRIBUTE_UNUSED)
{
  if (fix->fx_pcrel)
    switch (fix->fx_r_type)
      {
      case BFD_RELOC_8:
	fix->fx_r_type = BFD_RELOC_8_PCREL;
	break;
      case BFD_RELOC_16:
	fix->fx_r_type = BFD_RELOC_16_PCREL;
	break;
      case BFD_RELOC_32:
	fix->fx_r_type = BFD_RELOC_32_PCREL;
	break;
      case BFD_RELOC_64:
	fix->fx_r_type = BFD_RELOC_64_PCREL;
	break;
      default:
	break;
      }

  /* For tc_gen_reloc.  */
  fix->fx_addnumber = *value;

  if (fix->fx_addsy == NULL && !fix->fx_pcrel)
    {
      md_number_to_chars (fix->fx_frag->fr_literal + fix->fx_where, *value,
			  fix->fx_size);
      fix->fx_done = 1;
    }
  else
    /* Only the addend of the reloc matters, so this is checked by the
       linker.  */
    fix->fx_no_overflow = 1;
}

arelent *
tc_gen_reloc (asection *section ATTRIBUTE_UNUSED, fixS *fix)
{
  reloc_howto_type *howto = bfd_reloc_type_lookup (stdoutput, fix->fx_r_type);
  if (howto == NULL)
    {
      as_bad_where (fix->fx_file, fix->fx_line,
		    _("%s relocations aren't supported"),
		    bfd_get_reloc_code_name (fix->fx_r_type));
      return NULL;
    }

  arelent *reloc = notes_alloc (sizeof (arelent));
  reloc->sym_ptr_ptr = notes_alloc (sizeof (asymbol *));
  *reloc->sym_ptr_ptr = symbol_get_bfdsym (fix->fx_addsy);
  reloc->address = fix->fx_frag->fr_address + fix->fx_where;
  reloc->howto = howto;
  /* fx_offset would be relative to the start of the instruction.  */
  reloc->addend = (fix->fx_pcrel
		   ? fix->fx_addnumber + md_pcrel_from (fix) : fix->fx_offset);
  return reloc;
}
