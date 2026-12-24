/* Frost64-specific support for 64-bit ELF.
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
#include "elf-bfd.h"
#include "elf/frost64.h"
#include "libiberty.h"

#define FROST64_HOWTO(TYPE, SIZE, PCREL, OVERFLOW, MASK)		\
  HOWTO (TYPE,			/* type */				\
	 0,			/* rightshift */			\
	 SIZE,			/* size */				\
	 (SIZE) * 8,		/* bitsize */				\
	 PCREL,			/* pc_relative */			\
	 0,			/* bitpos */				\
	 OVERFLOW,		/* complain_on_overflow */		\
	 bfd_elf_generic_reloc,	/* special_function */			\
	 #TYPE,			/* name */				\
	 false,			/* partial_inplace */			\
	 0,			/* src_mask */				\
	 MASK,			/* dst_mask */				\
	 PCREL)			/* pcrel_offset */

/* Indexed by the relocation number.  */

static reloc_howto_type frost64_elf_howto_table[] =
{
  FROST64_HOWTO (R_FROST64_NONE, 0, false, complain_overflow_dont, 0),
  FROST64_HOWTO (R_FROST64_8, 1, false, complain_overflow_bitfield, 0xff),
  FROST64_HOWTO (R_FROST64_16, 2, false, complain_overflow_bitfield, 0xffff),
  FROST64_HOWTO (R_FROST64_32, 4, false, complain_overflow_bitfield,
		 0xffffffff),
  FROST64_HOWTO (R_FROST64_64, 8, false, complain_overflow_dont, ~(bfd_vma) 0),
  FROST64_HOWTO (R_FROST64_PC8, 1, true, complain_overflow_signed, 0xff),
  FROST64_HOWTO (R_FROST64_PC16, 2, true, complain_overflow_signed, 0xffff),
  FROST64_HOWTO (R_FROST64_PC32, 4, true, complain_overflow_signed,
		 0xffffffff),
  FROST64_HOWTO (R_FROST64_PC64, 8, true, complain_overflow_dont, ~(bfd_vma) 0),
};

static const struct
{
  bfd_reloc_code_real_type bfd_val;
  enum elf_frost64_reloc_type elf_val;
}
frost64_reloc_map[] =
{
  { BFD_RELOC_NONE, R_FROST64_NONE },
  { BFD_RELOC_8, R_FROST64_8 },
  { BFD_RELOC_16, R_FROST64_16 },
  { BFD_RELOC_32, R_FROST64_32 },
  { BFD_RELOC_64, R_FROST64_64 },
  { BFD_RELOC_CTOR, R_FROST64_64 },
  { BFD_RELOC_8_PCREL, R_FROST64_PC8 },
  { BFD_RELOC_16_PCREL, R_FROST64_PC16 },
  { BFD_RELOC_32_PCREL, R_FROST64_PC32 },
  { BFD_RELOC_64_PCREL, R_FROST64_PC64 },
};

static reloc_howto_type *
frost64_elf_reloc_type_lookup (bfd *abfd ATTRIBUTE_UNUSED,
			       bfd_reloc_code_real_type code)
{
  for (unsigned int i = 0; i < ARRAY_SIZE (frost64_reloc_map); i++)
    if (frost64_reloc_map[i].bfd_val == code)
      return &frost64_elf_howto_table[frost64_reloc_map[i].elf_val];
  return NULL;
}

static reloc_howto_type *
frost64_elf_reloc_name_lookup (bfd *abfd ATTRIBUTE_UNUSED, const char *name)
{
  for (unsigned int i = 0; i < ARRAY_SIZE (frost64_elf_howto_table); i++)
    if (strcasecmp (frost64_elf_howto_table[i].name, name) == 0)
      return &frost64_elf_howto_table[i];
  return NULL;
}

/* Return the howto for a relocation from an input file, or NULL after giving
   an error if it isn't a valid one.  */

static reloc_howto_type *
frost64_elf_howto (bfd *abfd, unsigned int r_type)
{
  if (r_type < ARRAY_SIZE (frost64_elf_howto_table))
    return &frost64_elf_howto_table[r_type];

  /* xgettext:c-format */
  _bfd_error_handler (_("%pB: unsupported relocation type %#x"), abfd, r_type);
  bfd_set_error (bfd_error_bad_value);
  return NULL;
}

static bool
frost64_elf_info_to_howto (bfd *abfd, arelent *cache_ptr,
			   Elf_Internal_Rela *dst)
{
  cache_ptr->howto = frost64_elf_howto (abfd, ELF64_R_TYPE (dst->r_info));
  return cache_ptr->howto != NULL;
}

/* Relocate a section.  See the comment above elf_backend_relocate_section in
   elf-bfd.h for what this has to do.  */

static int
frost64_elf_relocate_section (bfd *output_bfd,
			      struct bfd_link_info *info,
			      bfd *input_bfd,
			      asection *input_section,
			      bfd_byte *contents,
			      Elf_Internal_Rela *relocs,
			      Elf_Internal_Sym *local_syms,
			      asection **local_sections)
{
  Elf_Internal_Shdr *symtab_hdr = &elf_symtab_hdr (input_bfd);
  struct elf_link_hash_entry **sym_hashes = elf_sym_hashes (input_bfd);
  Elf_Internal_Rela *relend = relocs + input_section->reloc_count;

  for (Elf_Internal_Rela *rel = relocs; rel < relend; rel++)
    {
      unsigned long r_symndx = ELF64_R_SYM (rel->r_info);
      struct elf_link_hash_entry *h = NULL;
      asection *sec = NULL;
      const char *name;
      bfd_vma relocation;

      reloc_howto_type *howto
	= frost64_elf_howto (input_bfd, ELF64_R_TYPE (rel->r_info));
      if (howto == NULL)
	return false;

      if (r_symndx < symtab_hdr->sh_info)
	{
	  Elf_Internal_Sym *sym = local_syms + r_symndx;
	  sec = local_sections[r_symndx];
	  relocation = _bfd_elf_rela_local_sym (output_bfd, sym, &sec, rel);
	  name = bfd_elf_sym_name (input_bfd, symtab_hdr, sym, sec);
	}
      else
	{
	  bool unresolved_reloc, warned, ignored;

	  RELOC_FOR_GLOBAL_SYMBOL (info, input_bfd, input_section, rel,
				   r_symndx, symtab_hdr, sym_hashes,
				   h, sec, relocation,
				   unresolved_reloc, warned, ignored);
	  name = h->root.root.string;
	}

      if (sec != NULL && discarded_section (sec))
	RELOC_AGAINST_DISCARDED_SECTION (info, input_bfd, input_section,
					 rel, 1, relend, howto, 0, contents);

      if (bfd_link_relocatable (info) || howto->type == R_FROST64_NONE)
	continue;

      switch (_bfd_final_link_relocate (howto, input_bfd, input_section,
					contents, rel->r_offset, relocation,
					rel->r_addend))
	{
	case bfd_reloc_ok:
	  break;

	case bfd_reloc_overflow:
	  (*info->callbacks->reloc_overflow)
	    (info, h != NULL ? &h->root : NULL, name, howto->name, 0,
	     input_bfd, input_section, rel->r_offset);
	  break;

	case bfd_reloc_outofrange:
	  /* xgettext:c-format */
	  _bfd_error_handler
	    (_("%pB(%pA+%#" PRIx64 "): %s relocation is outside of the "
	       "section"),
	     input_bfd, input_section, (uint64_t) rel->r_offset, howto->name);
	  bfd_set_error (bfd_error_bad_value);
	  return false;

	default:
	  abort ();
	}
    }

  return true;
}

static bool
frost64_elf_object_p (bfd *abfd)
{
  return bfd_default_set_arch_mach (abfd, bfd_arch_frost64, bfd_mach_frost64);
}

#define TARGET_LITTLE_SYM		frost64_elf64_le_vec
#define TARGET_LITTLE_NAME		"elf64-frost64"
#define ELF_ARCH			bfd_arch_frost64
#define ELF_MACHINE_CODE		EM_FROST64
#define ELF_MAXPAGESIZE			0x1000

#define bfd_elf64_bfd_reloc_type_lookup	frost64_elf_reloc_type_lookup
#define bfd_elf64_bfd_reloc_name_lookup	frost64_elf_reloc_name_lookup
#define elf_info_to_howto		frost64_elf_info_to_howto
#define elf_backend_relocate_section	frost64_elf_relocate_section
#define elf_backend_object_p		frost64_elf_object_p
#define elf_backend_can_gc_sections	1
#define elf_backend_rela_normal		1

#include "elf64-target.h"
