/* HSTMATCH module=hstp_trans_main.prx start=0x00032cbc end=0x00032cc4 symbol=FUN_00032cbc lang=c99 */
/* Clone of src/eboot/FUN_00032c94.c (hstclone.py tag hb4): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Obj { char pad[4]; s32 f4; } Obj;
extern void FUN_00032c58(Obj *o);
void FUN_00032cbc(Obj *self, s32 v)
{
    self->f4 = v;
    FUN_00032c58(self);
}
