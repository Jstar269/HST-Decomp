/* HSTMATCH module=EBOOT.BIN start=0x00032c94 end=0x00032c9c symbol=FUN_00032c94 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Obj { char pad[4]; s32 f4; } Obj;
extern void FUN_00032c30(Obj *o);
void FUN_00032c94(Obj *self, s32 v)
{
    self->f4 = v;
    FUN_00032c30(self);
}
