/* HSTMATCH module=hstp_trans_main.prx start=0x0002ff18 end=0x0002ff2c symbol=FUN_0002ff18 lang=c99 */
/* Clone of src/eboot/FUN_0002fef0.c (hstclone.py tag hb4): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Inner { char pad[24]; s32 *tbl; char pad2[16]; u16 n; } Inner;
typedef struct Obj { char pad[16]; Inner *inner; } Obj;
extern void FUN_0002fc30(s32 *t, u32 n, u32 x);
void FUN_0002ff18(Obj *self, u32 x)
{
    FUN_0002fc30(self->inner->tbl, self->inner->n, x);
}
