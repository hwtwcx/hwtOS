
#include "EfiLoad.h"
#include "Library/MemoryAllocationLib.h"
#include "Library/UefiBootServicesTableLib.h"
#include "ProcessorBind.h"
#include "Protocol/GraphicsOutput.h"
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiMultiPhase.h"
#include "Uefi/UefiSpec.h"
#include "memory.h"
#include "video.h"
#include <Library/UefiLib.h>
#include <Uefi.h>

typedef struct __attribute__((packed)) {
  UINT32 Version;
  UINT32 HorizontalResolution;
  UINT32 VerticalResolution;
  EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
  EFI_PIXEL_BITMASK PixelInformation;
  UINT32 PixelsPerScanLine;
  EFI_PHYSICAL_ADDRESS FrameBufferBase;
} bootconfig;

EFI_STATUS EFIAPI UefiMain(IN EFI_HANDLE ImageHandle,
                           IN EFI_SYSTEM_TABLE *SystemTable) {
  Print(L"all start\n");
  EFI_PHYSICAL_ADDRESS EntryPoint;
  EFI_STATUS stauts;
  bootconfig param;
  UINTN MemoryMapSize = 0;
  EFI_MEMORY_DESCRIPTOR *Memory_Description;
  UINTN MapKey;
  int count = 5;
  UINTN DescriptSize;
  UINT32 DescriptVersion;
  struct Class_Memory_Controling *object;
  object = Create_Object();
// creat bitmap
get_memoty_table_1:
  stauts = gBS->GetMemoryMap(&MemoryMapSize, NULL, &MapKey, &DescriptSize,
                             &DescriptVersion);
  if (stauts == EFI_BUFFER_TOO_SMALL) {
    MemoryMapSize += 100;
    gBS->AllocatePool(EfiRuntimeServicesData, MemoryMapSize,
                      (VOID **)&Memory_Description);

    stauts = gBS->GetMemoryMap(&MemoryMapSize, Memory_Description, &MapKey,
                               &DescriptSize, &DescriptVersion);
  }

  if (stauts == EFI_INVALID_PARAMETER) {
    if (count == 0) {
      return stauts;
    }
    count--;

    goto get_memoty_table_1;
  } else
    return EFI_INVALID_PARAMETER;
  int _ = 0;
  for (int i = 0; i <= MemoryMapSize / DescriptSize; i++) {
    _ += (Memory_Description[i].NumberOfPages);
  }
  int meory_size = _ >> 2;
  object->total_memory = meory_size;
  object->init_bitmap(object);
  MemSet((EFI_PHYSICAL_ADDRESS)Memory_Description, MemoryMapSize, 0);
  // kernel preloading
  stauts = LoadEfi(&ImageHandle, &EntryPoint);
  if (EFI_ERROR(stauts)) {
    return EFI_UNSUPPORTED;
  }
  EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *info = NULL;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP;
  stauts = video_init((VOID **)&info, (VOID **)&GOP);
  if (EFI_ERROR(stauts)) {
    return EFI_UNSUPPORTED;
  }
  // kernel preloading end
  //  param passing
  param.HorizontalResolution = info->HorizontalResolution;
  param.VerticalResolution = info->VerticalResolution;
  param.PixelInformation = info->PixelInformation;
  param.PixelFormat = info->PixelFormat;
  param.PixelsPerScanLine = info->PixelsPerScanLine;
  param.Version = info->Version;
  param.FrameBufferBase = GOP->Mode->FrameBufferBase;
  // param passing end
  count = 5;
get_memoty_table:
  stauts = gBS->GetMemoryMap(&MemoryMapSize, NULL, &MapKey, &DescriptSize,
                             &DescriptVersion);
  if (stauts == EFI_BUFFER_TOO_SMALL) {

    MemoryMapSize += 100;
    gBS->AllocatePool(EfiRuntimeServicesData, MemoryMapSize,
                      (VOID **)&Memory_Description);

    stauts = gBS->GetMemoryMap(&MemoryMapSize, Memory_Description, &MapKey,
                               &DescriptSize, &DescriptVersion);
  }

  if (stauts == EFI_INVALID_PARAMETER) {
    if (count == 0) {
      return stauts;
    }
    count--;

    goto get_memoty_table;
  } else
    return EFI_INVALID_PARAMETER;

  object->init_memory_system(object, (int *)Memory_Description,
                             MemoryMapSize / DescriptSize, DescriptSize);
  for (int i = 0; i <= (param.HorizontalResolution * param.VerticalResolution);
       i++) {
    ((int *)param.FrameBufferBase)[i] = 0x000;
  }
  stauts = gBS->ExitBootServices(ImageHandle, MapKey);

  return EFI_SUCCESS;
}
