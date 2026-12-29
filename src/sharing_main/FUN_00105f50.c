/* HSTMATCH module=hstp_trans_main.prx start=0x00105f50 end=0x00105fe4 symbol=FUN_00105f50 lang=c99 */
/* Clone of src/eboot/FUN_0010061c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2/v0) corrected by an AI agent: the result is one variable `value = r; if (r == 0 || count <= 0) value = 0;` stored once (the if/else-with-two-stores form threads the jumps differently); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00014788(void *param_1, int *param_2);
extern void FUN_000149a8(void *param_1, u32 *param_2);
extern u32 FUN_0004cd8c(char *param_1, int *param_2, int param_3, int param_4);
extern void FUN_00051ad8(void *param_1, u32 *param_2, u32 param_3);
extern void FUN_00051d38(float param_1, void *param_2);
extern int DAT_0037f7f0;

#define PATH_BUF_WORDS 64

typedef struct FileOwner {
  char pad00[0x50];
  u32 fileData;             /* 0x50 loaded file, 0 when missing or empty */
} FileOwner;

/* Sets up the base object, then loads the file named `name` plus a suffix into fileData. */
void FUN_00105f50(FileOwner *self,u32 *name,u32 arg)
{
  u32 data;
  u32 path [PATH_BUF_WORDS];
  int size;
  
  FUN_00051ad8(self,name,arg);
  FUN_00051d38(100000.0f,self);
  FUN_000149a8(path,name);
  FUN_00014788(path,&DAT_0037f7f0);
  data = FUN_0004cd8c((char *)path,&size,0x10,1);
  {
    u32 value = data;
    if (data == 0 || size <= 0) value = 0;
    self->fileData = value;
  }
}
