#include "video.h"
#include "Base.h"
#include "ProcessorBind.h"

#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiSpec.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Uefi.h>
EFI_STATUS video_init(VOID **info, VOID **GOP) {
  EFI_STATUS Staus;
  EFI_HANDLE *buffer = NULL;
  UINTN HandleCount = 0;
  // get LocateHandleBuffer
  //
  //
  Staus = gBS->LocateHandleBuffer(ByProtocol, &gEfiGraphicsOutputProtocolGuid,
                                  NULL, &HandleCount, &buffer);
  if (EFI_ERROR(Staus)) {
    Print(L"video video_init LocateHandleBuffer error\n");
    return EFI_UNSUPPORTED;
  }
  // assess each gop has bigest FrameBufferSize
  //
  //
  EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;
  UINTN max_size = 0;
  UINTN max_pos = 0;
  for (int i = 0; i < HandleCount; i++) {
    Staus = gBS->HandleProtocol(buffer[i], &gEfiGraphicsOutputProtocolGuid,
                                (VOID **)&gop);
    if (EFI_ERROR(Staus)) {
      Print(L"video video_init HandleProtocol error\n");
      return EFI_UNSUPPORTED;
    }
    if (gop->Mode->FrameBufferSize > max_size) {
      max_size = gop->Mode->FrameBufferSize;
      max_pos = i;
    }
  }
  Staus = gBS->HandleProtocol(buffer[max_pos], &gEfiGraphicsOutputProtocolGuid,
                              (VOID **)&gop);
  gBS->FreePool((void *)buffer);
  // assess which mode is biggest FrameBufferSize
  //
  //
  UINTN sizeofinfo;
  EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *INFO = NULL;
  max_pos = 0;
  max_size = 0;
  for (int i = 0; i < gop->Mode->MaxMode; i++) {
    Staus = gop->QueryMode(gop, i, &sizeofinfo, &INFO);
    if (EFI_ERROR(Staus)) {
      continue;
    }
    if (INFO->HorizontalResolution * INFO->VerticalResolution > max_pos) {
      max_size = INFO->HorizontalResolution * INFO->VerticalResolution;
      max_pos = i;
    }
  }
  gop->SetMode(gop, max_pos);
  Staus = gop->QueryMode(gop, max_pos, &sizeofinfo, &INFO);
  *info = (VOID *)INFO;
  *GOP = (VOID *)gop;
  return EFI_SUCCESS;
}
