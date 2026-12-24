/* tc-frost64.h -- Header file for tc-frost64.c.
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

#ifndef TC_FROST64
#define TC_FROST64

#define TARGET_ARCH bfd_arch_frost64
#define TARGET_FORMAT "elf64-frost64"
#define TARGET_BYTES_BIG_ENDIAN 0

#define LISTING_HEADER "Frost64 GAS "

/* Used to fill the gaps from aligning code.  */
#define NOP_OPCODE FROST64_OP_NOP
#include "opcode/frost64.h"

/* .-foo gets turned into PC relative relocs.  */
#define DIFF_EXPR_OK 1

/* We don't need to handle .word strangely.  */
#define WORKING_DOT_WORD

/* Values passed to md_apply_fix don't include the symbol value.  */
#define MD_APPLY_SYM_VALUE(FIX) 0

#define md_number_to_chars number_to_chars_littleendian

#define md_undefined_symbol(NAME) 0
#define md_operand(EXP)

#define md_parse_name(NAME, EXP, MODE, C) frost64_parse_name (NAME, EXP)
extern bool frost64_parse_name (const char *, struct expressionS *);

/* Every instruction has a fixed size, so nothing ever gets relaxed.  */
#define md_estimate_size_before_relax(FRAG, SEG) \
  (as_fatal (_("unexpected call to %s"), __func__), 0)
#define md_convert_frag(ABFD, SEG, FRAG) \
  as_fatal (_("unexpected call to %s"), __func__)

#define md_section_align(SEGMENT, SIZE) (SIZE)

#endif /* TC_FROST64 */
