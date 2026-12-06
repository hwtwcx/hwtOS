
#include "ProcessorBind.h"
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiSpec.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Uefi.h>
typedef UINT16 Elf64_Half;
typedef UINT32 Elf64_Word;
typedef UINT64 Elf64_Addr;
typedef UINT64 Elf64_Off;
typedef UINT64 Elf64_Xword;

typedef struct __attribute__((packed)) {
  Elf64_Word p_type; /* Segment type */             // 4 bytes
  Elf64_Word p_flags;                               /* Segment flags */
  Elf64_Off p_offset; /* Segment file offset */     // 8 bytes
  Elf64_Addr p_vaddr; /* Segment virtual address */ // 8 bytes
  Elf64_Addr p_paddr; /* Segment physical address */
  Elf64_Xword p_filesz; /* Segment size in file */ // 8 bytes
  Elf64_Xword p_memsz;                             /* Segment size in memory */
  Elf64_Xword p_align;                             /* Segment alignment */
} Elf64_Phdr;
typedef struct __attribute__((packed)) {
  unsigned char e_ident[16];
  Elf64_Half e_type;
  Elf64_Half e_machine;
  Elf64_Word e_version;
  Elf64_Addr e_entry;
  Elf64_Off e_phoff;
  Elf64_Off e_shoff;
  Elf64_Word e_flags;
  Elf64_Half e_ehsize;
  Elf64_Half e_phentsize;
  Elf64_Half e_phnum;
  Elf64_Half e_shentsize;
  Elf64_Half e_shnum;
  Elf64_Half e_shstrndx;
} Elf64_Ehdr;
EFI_STATUS LoadEfi(EFI_HANDLE *ImageHandle, UINT64 *EntryPoint);
