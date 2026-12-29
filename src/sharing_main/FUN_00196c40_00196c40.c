/* HSTMATCH module=hstp_trans_main.prx start=0x00196c40 end=0x00196cec symbol=FUN_00196c40 lang=c99 */
/* Clone of src/eboot/FUN_0018a4f4_0018a4f4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/layout_list.h"

extern void FUN_00226564(void *);

/* Place every item of the list: write its quad's rectangle from the list origin, item offset and list size. */
void FUN_00196c40(LayoutList *self, LayoutItem *item)
{
  int count;
  int i;

  FUN_00226564(&self->vtableD0);
  i = 0;
  if (0 < self->count) {
    do {
      if (item->quad != 0) {
        int x = self->originX + item->x;
        int y = self->originY + self->scrollY + item->y;
        item->quad->left = x;
        item->quad->right = x + self->width;
        item->quad->top = y;
        item->quad->bottom = y + self->height;
      }
      count = self->count;
      ++i;
      item++;
    } while (i < count);
  }
}
