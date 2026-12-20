#pragma once
#include "ProcessorBind.h"
#include "Uefi/UefiBaseType.h"
#include "Uefi/UefiSpec.h"
typedef struct BitMap {
  void *bitmap_address;
  UINT64 total_memory;
  UINT64 free_pages;
} Bitmap;
typedef struct Class_Memory_Controling {
  int total_memory;          // total memory pages number(1 page for 4kb)
  int *memory_table_address; // the pointer which point to the start of
                             // memory_table
  int numbers;          // total number of the memory entry which is gotten by
                        // GetMemoryMap  at first
  int present_number;   // the max entry used now
  int Description_size; // every memory entry`s size
  Bitmap *bitmap_;      // bitmap struct
  int (*init_memory_system)(struct Class_Memory_Controling *these,
                            int *memory_table_address, int numbers,
                            int Description_size); // init
  int (*get_memory_safe)(struct Class_Memory_Controling *these, int sizes,
                         int type);                          // get memory
  int (*init_bitmap)(struct Class_Memory_Controling *these); // init bitmap
} Class_Memory_Controling;
int init_bitmap(struct Class_Memory_Controling *these);
int init_memory_system(struct Class_Memory_Controling *these,
                       int *memory_table_address, int numbers,
                       int Description_size);
int get_memory_safe(struct Class_Memory_Controling *these, int sizes, int type);
int MemSet(EFI_PHYSICAL_ADDRESS start, int size, int context);
struct Class_Memory_Controling *Create_Object();
