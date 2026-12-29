/* HSTMATCH module=hstp_trans_main.prx start=0x00048b70 end=0x00048bec symbol=FUN_00048b70 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/obj_destroy_00048e7c.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the layers of the containers are those of hst/container_layers.h; exact match verified; names and types await human review. */
/* A vector whose data class destroys the elements and frees them. */
#include "hst/container_layers.h"

struct Tag {};
extern "C" void FUN_00048bec(void *vec, int count, Tag);
extern "C" void FUN_00000a00(void *);

struct VectorData {
  void *data;
  int size;
  ~VectorData()
  {
    FUN_00048bec(this, size, Tag());
    if (data != 0)
      FUN_00000a00(data);
  }
};

/* Deleting destructor of the vector. */
extern "C" Vector<VectorData> *FUN_00048b70(Vector<VectorData> *self, short flag)
{
  if (self != 0) {
    self->~Vector();
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
