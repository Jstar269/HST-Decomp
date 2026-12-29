/* HSTMATCH module=EBOOT.BIN start=0x0005ec14 end=0x0005ed18 symbol=FUN_0005ec14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the objects are the MotionModel and the Motion of hst/model.h, and one local holds the motion; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/model.h"

extern "C" {
void *FUN_00000bcc(unsigned size);
Motion *FUN_0005d638(void *memory, const char *path, ModelResource *resource, const char *folder, int p5, const char *p6, const char *p7, const char *p8);
Motion *FUN_0005d818(Motion *self, short delete_flag);
void FUN_0005ed18(MotionModel *self, u32 index, Motion *motion);
}

/* Makes the motion of a file (dropping it again when it has no tracks), stores it at the index and sets the bit of the index. No path stores none. */
extern "C" void FUN_0005ec14(MotionModel *self, u32 index, const char *path, const char *folder, int p5, const char *p6, const char *p7, const char *p8)
{
  Motion *motion = 0;
  if (path != 0) {
    motion = (Motion *)FUN_00000bcc(sizeof(Motion));
    if (motion != 0)
      motion = FUN_0005d638(motion, path, self->model.resource, folder, p5, p6, p7, p8);
    if (motion->count == 0) {
      FUN_0005d818(motion, 1);
      motion = 0;
    }
  }
  FUN_0005ed18(self, index, motion);
  self->bits[index >> 5] |= 1u << (index & 0x1f);
}
