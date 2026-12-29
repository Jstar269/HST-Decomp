/* HSTMATCH module=hstp_trans_main.prx start=0x000fbf44 end=0x000fbfa8 symbol=FUN_000fbf44 lang=c99 */
/* Clone of src/eboot/entry_copy_000f6850.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (tool not recorded; entry copy: position by field, rotation as a struct); exact match verified; names and types await human review. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
  Vec3 pos;
  int pad;
  Vec4 rot;
  int a;
  int b;
  unsigned char c;
} Entry;

typedef struct EntryHolder {
  char pad00[0x830];
  Entry **entries;  /* 0x830 table of entry pointers */
} EntryHolder;

/* Copy src into the index-th entry of the table. */
void FUN_000fbf44(EntryHolder *self,int index,Entry *src)
{
  Entry *e = self->entries[index];
  e->pos.x = src->pos.x;
  e->pos.y = src->pos.y;
  e->pos.z = src->pos.z;
  e->rot = src->rot;
  e->a = src->a;
  e->b = src->b;
  e->c = src->c;
}
