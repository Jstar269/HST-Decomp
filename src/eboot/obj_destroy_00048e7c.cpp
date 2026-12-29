/* HSTMATCH module=EBOOT.BIN start=0x00048e7c end=0x00048ef8 symbol=FUN_00048e7c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the layers of the containers are those of hst/container_layers.h; exact match verified; names and types await human review. */
/* A vector whose data class destroys the elements and frees them. */
#include "hst/container_layers.h"

struct Tag {};
extern "C" void FUN_00048ef8(void *vec, int count, Tag);
extern "C" void FUN_00000a00(void *);

struct VectorData {
  void *data;
  int size;
  ~VectorData()
  {
    FUN_00048ef8(this, size, Tag());
    if (data != 0)
      FUN_00000a00(data);
  }
};

/* Deleting destructor of the vector. */
extern "C" Vector<VectorData> *FUN_00048e7c(Vector<VectorData> *self, short flag)
{
  if (self != 0) {
    self->~Vector();
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
