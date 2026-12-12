#include "EfiLoad.h"
#include "Library/BaseMemoryLib.h"

#include "ProcessorBind.h"
#include "Protocol/LoadedImage.h"
#include "Protocol/SimpleFileSystem.h"
#include "Protocol/SimpleTextIn.h"
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiMultiPhase.h"
#include "Uefi/UefiSpec.h"
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiLib.h>
EFI_STATUS LoadEfi(EFI_HANDLE *ImageHandle, UINT64 *EntryPoint) {
  EFI_STATUS State;
  EFI_LOADED_IMAGE_PROTOCOL *LoadedImage;
  EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs;
  EFI_FILE_PROTOCOL *Root;
  EFI_FILE_PROTOCOL *file;
  // prepare for file system init
  //
  //
  State = gBS->HandleProtocol(*ImageHandle, &gEfiLoadedImageProtocolGuid,
                              (VOID **)&LoadedImage);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi HandleProtocol1 Error \n");
    return 1;
  }
  State = gBS->HandleProtocol(LoadedImage->DeviceHandle,
                              &gEfiSimpleFileSystemProtocolGuid, (VOID **)&fs);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi HandleProtocol2 Error\n");
    return 1;
  }
  State = fs->OpenVolume(fs, &Root);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi OpenVolume Error\n");
    return 1;
  }
  State = Root->Open(Root, &file, L"\\kernel.elf", EFI_FILE_MODE_READ, 8);
  if (State) {
    Print(L"EfiLoad.c LoadEfi OpenVolume Error\n");
    return 1;
  }
  //
  //
  //
  // read basic header data
  UINTN readsize = sizeof(Elf64_Ehdr);
  Elf64_Ehdr *header = AllocatePool(readsize);

  State = file->Read(file, &readsize, header);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad LoadEfi Read1 Error\n");
    file->Close(file);
    return 1;
  }
  // load efi to physical memory by physical address in header
  //
  //
  *EntryPoint = (EFI_PHYSICAL_ADDRESS)header->e_entry;
  readsize = header->e_phnum * header->e_phentsize;
  Elf64_Phdr *phdr = AllocatePool(readsize);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi AllocatePool Error\n");
    file->Close(file);
    return 1;
  }
  State = file->SetPosition(file, header->e_phoff);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi SetPosition Error\n");
    file->Close(file);
    return 1;
  }
  State = file->Read(file, &readsize, (void *)phdr);
  if (EFI_ERROR(State)) {
    Print(L"EfiLoad.c LoadEfi Read2 Error\n");
    file->Close(file);
    return 1;
  }
  // process each phdr
  //
  //
  for (int i = 0; i < header->e_phnum; i++) {
    Elf64_Phdr *ph = &phdr[i];
    if (ph->p_type != 1)
      continue;
    int pages = EFI_SIZE_TO_PAGES(ph->p_memsz);
    EFI_PHYSICAL_ADDRESS addr = (EFI_PHYSICAL_ADDRESS)ph->p_paddr;
    State = gBS->AllocatePages(AllocateAddress, EfiRuntimeServicesCode, pages,
                               &addr);
    if (EFI_ERROR(State)) {
      Print(L"EfiLoad LoadEfi for %d ", i);
      file->Close(file);
      return EFI_UNSUPPORTED;
    }
    ZeroMem((void *)addr, (UINTN)ph->p_memsz);
    readsize = (UINTN)ph->p_filesz;

    State = file->Read(file, &readsize, (void *)addr);
    if (EFI_ERROR(State)) {
      Print(L"EfiLoad.C LoadEfi last read Error\n");
      file->Close(file);
      return EFI_UNSUPPORTED;
    }
  }
  FreePool(phdr);

  file->Close(file);
  return 0;
}
