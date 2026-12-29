/* HSTMATCH module=hstp_trans_main.prx start=0x0005fa04 end=0x0005fb08 symbol=FUN_0005fa04 lang=c++ */
/* Clone of src/eboot/create_item_and_set_bit_0005ec14.cpp (hstclone.py tag km1): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with the MotionModel and the Motion of hst/model.h; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/model.h"

extern "C" {
void *FUN_00000bcc(unsigned size);
Motion *FUN_0005e454(void *memory, const char *path, ModelResource *resource, const char *folder, int p5, const char *p6, const char *p7, const char *p8);
Motion *FUN_0005e634(Motion *self, short delete_flag);
void FUN_0005fb08(MotionModel *self, u32 index, Motion *motion);
}

/* Makes the motion of a file (dropping it again when it has no tracks), stores it at the index and sets the bit of the index. No path stores none. */
extern "C" void FUN_0005fa04(MotionModel *self, u32 index, const char *path, const char *folder, int p5, const char *p6, const char *p7, const char *p8)
{
  Motion *motion = 0;
  if (path != 0) {
    motion = (Motion *)FUN_00000bcc(sizeof(Motion));
    if (motion != 0)
      motion = FUN_0005e454(motion, path, self->model.resource, folder, p5, p6, p7, p8);
    if (motion->count == 0) {
      FUN_0005e634(motion, 1);
      motion = 0;
    }
  }
  FUN_0005fb08(self, index, motion);
  self->bits[index >> 5] |= 1u << (index & 0x1f);
}
