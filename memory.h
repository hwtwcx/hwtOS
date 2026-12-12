#pragma once
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiSpec.h"

typedef struct Class_Memory_Controling {
  int *memory_table_address;
  int numbers;
  int present_number;
  int Description_size;
  int (*init_memory_system)(struct Class_Memory_Controling *these,
                            int *memory_table_address, int numbers,
                            int Description_size);
  int (*get_memory_safe)(struct Class_Memory_Controling *these, int sizes,
                         int type);
} Class_Memory_Controling;
int init_memory_system(struct Class_Memory_Controling *these,
                       int *memory_table_address, int numbers,
                       int Description_size);
int get_memory_safe(struct Class_Memory_Controling *these, int sizes, int type);
int MemSet(EFI_PHYSICAL_ADDRESS start, int size, int context);
struct Class_Memory_Controling *Create_Object();
