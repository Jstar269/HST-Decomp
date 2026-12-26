/* HSTMATCH module=EBOOT.BIN start=0x00253f38 end=0x00254114 symbol=FUN_00253f38 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef struct { char pad[0x1b4]; int state; } RowInfo;
typedef struct { char pad[0x50]; RowInfo *info; } RowOwner;
typedef struct { char pad[0x24]; unsigned char flag; } RowFlags;
typedef struct { char pad[0x18]; RowFlags flags; char tail[0x120-0x3d]; } Row;
extern Row DAT_003417b8[];
extern RowOwner *DAT_0034b340[];
extern char DAT_002fcd88[];
extern char DAT_0030ebf4[];
extern char DAT_002fcda0[];
extern char DAT_002fcdcc[];
extern char DAT_002fcde8[];
extern char DAT_002fce14[];
extern char DAT_002fce40[];
extern char DAT_002fce6c[];
extern char DAT_002fce88[];
extern char DAT_002fcea4[];
extern char DAT_002fced4[];
extern void FUN_000143b0();
extern void FUN_0001ca58();
extern void FUN_0001cb88();
extern void FUN_00092e50();

void FUN_00253f38(int row)
{
  RowFlags *flags;
  RowOwner **slot;
  int state;
  char label[256];
  char path[256];

  flags = &DAT_003417b8[row].flags;
  slot = &DAT_0034b340[row];
  state = (*slot)->info ? (*slot)->info->state : 0;
  if (state >= 15) {
    FUN_0001ca58(DAT_0030ebf4,DAT_002fcd88);
    if (flags->flag == 0) {
      FUN_00092e50(*slot,0,DAT_002fcda0,DAT_002fcdcc,0,1);
      FUN_00092e50(*slot,1,DAT_002fcde8,DAT_002fcdcc,0,1);
    }
    else {
      FUN_00092e50(*slot,0,DAT_002fce14,DAT_002fcdcc,0,1);
      FUN_00092e50(*slot,1,DAT_002fce40,DAT_002fcdcc,0,1);
    }
    FUN_0001cb88(DAT_0030ebf4);
  }
  else {
    FUN_0001ca58(DAT_0030ebf4,DAT_002fce6c,state);
    FUN_000143b0(label,DAT_002fce88,state);
    FUN_000143b0(path,DAT_002fcea4,state,state);
    FUN_00092e50(*slot,0,path,label,0,1);
    FUN_000143b0(path,DAT_002fced4,state,state);
    FUN_00092e50(*slot,1,path,label,0,1);
    FUN_0001cb88(DAT_0030ebf4);
  }
}
