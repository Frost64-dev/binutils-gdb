#include "sysdep.h"
#include "bfd.h"
#include "libbfd.h"
#include "elf-bfd.h"

/* Define ELF machine ID (add to include/elf/common.h) */
#ifndef EM_FROST64
#define EM_FROST64 0xF564 /* Frost64 custom architecture */
#endif

/* Page alignment for ELF sections */
#define ELF_MAXPAGESIZE 0x1000

/* No relocations for now */
static reloc_howto_type frost64_elf_howto_table[] = { };

/* Identify ELF Frost64 objects */
static bool
frost64_elf_object_p (bfd *abfd)
{
  if (elf_elfheader (abfd)->e_machine == EM_FROST64)
    {
      bfd_default_set_arch_mach (abfd, bfd_arch_frost64, 0);
      return true;
    }
  return false;
}

const bfd_arch_info_type bfd_frost64_arch =
  {
    64,			/* wordsize */
    64,			/* address size */
    8,			/* alignment size */
    bfd_arch_frost64,	/* architecture */
    bfd_mach_frost64,	/* machine */
    "frost64",		/* name */
    "Frost64", /* print name */
    1,			/* default section alignment */
    true,		/* default is big endian */
    bfd_default_compatible,
    bfd_default_scan,
    bfd_arch_default_fill,
    NULL,
    0
  };

/* Define the target vector */
#define TARGET_LITTLE_SYM        frost64_elf64_le_vec
#define TARGET_LITTLE_NAME       "elf64-frost64"
#define ELF_ARCH                 bfd_arch_frost64
#define ELF_MACHINE_CODE         EM_FROST64
#define ELF_MAXPAGESIZE          0x1000
#define ELF_MINPAGESIZE          0x1000
#define ELF64_TARGET            1
#define TARGET_LITTLE_ENDIAN    1

/* No relocations, no dynamic linking */
#define elf_backend_can_gc_sections       0
#define elf_backend_rela_normal           1
#define elf_backend_can_refcount          0
#define elf_backend_can_mkobject          1
#define elf_backend_can_make_relative     0
#define elf_backend_default_execstack     0

#define bfd_elf64_bfd_reloc_type_lookup   NULL
#define bfd_elf64_bfd_reloc_name_lookup   NULL
#define elf_info_to_howto                 NULL
#define elf_info_to_howto_rel             NULL

#include "elf64-target.h"