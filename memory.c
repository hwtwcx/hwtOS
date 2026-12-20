#include "memory.h"
#include "Library/UefiBootServicesTableLib.h"
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiMultiPhase.h"
#include "Uefi/UefiSpec.h"
int init_memory_system(struct Class_Memory_Controling *these,
                       int *memory_table_address, int numbers,
                       int Description_size) {
  these->present_number = numbers;
  these->numbers = numbers;
  these->memory_table_address = memory_table_address;
  these->Description_size = Description_size;
  EFI_MEMORY_DESCRIPTOR *memory = (EFI_MEMORY_DESCRIPTOR *)
      memory_table_address; // statistic total memory size
  for (int i = 0; i <= numbers - 1; i++) {
    these->total_memory += memory[i].NumberOfPages;
  }
  // clean memory without use

  for (int i = 0; i <= numbers - 1; i++) {
    switch (memory[i].Type) {
    case EfiLoaderData:
      goto cleanup;
    case EfiLoaderCode:
      goto cleanup;
    case EfiBootServicesCode:
      goto cleanup;
    case EfiBootServicesData:
      goto cleanup;
    }
  cleanup:
    memory[i].Type = EfiConventionalMemory;
    MemSet(memory[i].PhysicalStart, memory[i].NumberOfPages * 1024, 0);
  }
  // clean memory without use end
  // combines same memory
  for (int i = 1; i <= these->present_number; i++) {
    if (memory[i].Type == memory[i - 1].Type &&
        memory[i].Attribute == memory[i - 1].Attribute) {
      memory[i - 1].NumberOfPages += memory[i].NumberOfPages;
      for (int j = i; j <= these->present_number; j++) {
        memory[j] = memory[j + 1];
      }
      these->present_number--;
    }
  }
  return 0;
}
int init_bitmap(struct Class_Memory_Controling *these) {

  int staut;
  staut = gBS->AllocatePool(EfiRuntimeServicesData, sizeof(struct BitMap),
                            (void **)&these->bitmap_);
  if (EFI_ERROR(staut)) {
    return 1;
  }
  staut = gBS->AllocatePool(EfiRuntimeServicesData,
                            these->total_memory >> 2, // 4bit for 4kb page
                            (void **)(these->bitmap_->bitmap_address));
  if (EFI_ERROR(staut)) {
    return 1;
  }
  return 0;
}
int get_memory_safe(struct Class_Memory_Controling *these, int sizes,
                    int type) {
  return 0;
}
int MemSet(EFI_PHYSICAL_ADDRESS start, int size, int context) {
  int *Dec = (int *)start;
  for (int i = 0; i <= size; i++) {
    Dec[i] = context;
  }
  return 0;
}
struct Class_Memory_Controling *Create_Object() {
  struct Class_Memory_Controling *object;
  gBS->AllocatePool(EfiRuntimeServicesData,
                    sizeof(struct Class_Memory_Controling), (VOID **)&object);
  object->Description_size = 0;
  object->numbers = 0;
  object->present_number = 0;
  object->memory_table_address = 0;
  object->get_memory_safe = get_memory_safe;
  object->init_memory_system = init_memory_system;
  object->init_bitmap = init_bitmap;
  return object;
}
