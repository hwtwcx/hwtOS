#include "Base.h"
#include "EfiLoad.h"
#include "ProcessorBind.h"
#include "Protocol/GraphicsOutput.h"
#include "Uefi/UefiBaseType.h"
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
  param.HorizontalResolution = info->HorizontalResolution;
  param.VerticalResolution = info->VerticalResolution;
  param.PixelInformation = info->PixelInformation;
  param.PixelFormat = info->PixelFormat;
  param.PixelsPerScanLine = info->PixelsPerScanLine;
  param.Version = info->Version;
  param.FrameBufferBase = GOP->Mode->FrameBufferBase;
  typedef int (*kernel)(bootconfig *);
  kernel func = (kernel)EntryPoint;
  int result = func(&param);
  if (result == GOP->Mode->FrameBufferBase) {
    Print(L"ture");
  }
  return EFI_SUCCESS;
}
