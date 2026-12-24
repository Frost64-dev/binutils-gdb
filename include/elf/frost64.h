/* Frost64 ELF support for BFD.
   Copyright (C) 2025-2026 Free Software Foundation, Inc.

   This file is part of BFD, the Binary File Descriptor library.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software Foundation,
   Inc., 51 Franklin Street - Fifth Floor, Boston, MA 02110-1301, USA.  */

#ifndef _ELF_FROST64_H
#define _ELF_FROST64_H

#include "elf/reloc-macros.h"

/* Every field that can be relocated is a whole number of bytes, in both
   instructions and data, so all that is needed is one of each size.  All of
   them are RELA relocations.

   S is the value of the symbol, A is the addend, and P is the address of the
   field that is being relocated, not of the instruction that it is in.  */

START_RELOC_NUMBERS (elf_frost64_reloc_type)
  RELOC_NUMBER (R_FROST64_NONE, 0)
  RELOC_NUMBER (R_FROST64_8, 1)		/* S + A  */
  RELOC_NUMBER (R_FROST64_16, 2)	/* S + A  */
  RELOC_NUMBER (R_FROST64_32, 3)	/* S + A  */
  RELOC_NUMBER (R_FROST64_64, 4)	/* S + A  */
  RELOC_NUMBER (R_FROST64_PC8, 5)	/* S + A - P  */
  RELOC_NUMBER (R_FROST64_PC16, 6)	/* S + A - P  */
  RELOC_NUMBER (R_FROST64_PC32, 7)	/* S + A - P  */
  RELOC_NUMBER (R_FROST64_PC64, 8)	/* S + A - P  */
END_RELOC_NUMBERS (R_FROST64_max)

#endif /* _ELF_FROST64_H */
