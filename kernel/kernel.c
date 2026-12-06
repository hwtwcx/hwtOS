#include "kernel.h"
int __attribute__((__ms_abi__)) Kernel(bootconfig *param) {
  return param->FrameBufferBase;
}
