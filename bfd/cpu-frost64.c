/* BFD support for the Frost64 architecture.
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

#include "sysdep.h"
#include "bfd.h"
#include "libbfd.h"

/* Fill gaps in code with nop.  An opcode of 0 is add.  */

static void *
frost64_arch_fill (bfd_size_type count,
		   bool is_bigendian ATTRIBUTE_UNUSED,
		   bool code)
{
  void *fill = bfd_malloc (count);

  if (fill != NULL)
    memset (fill, code ? 0x51 : 0, count);
  return fill;
}

const bfd_arch_info_type bfd_frost64_arch =
{
  64,			/* Bits in a word.  */
  64,			/* Bits in an address.  */
  8,			/* Bits in a byte.  */
  bfd_arch_frost64,
  bfd_mach_frost64,
  "frost64",		/* Architecture name.  */
  "Frost64",		/* Printable name.  */
  3,			/* Section alignment power.  */
  true,			/* The default machine.  */
  bfd_default_compatible,
  bfd_default_scan,
  frost64_arch_fill,
  NULL,			/* Next in list.  */
  0			/* Maximum offset of a reloc into an insn.  */
};
