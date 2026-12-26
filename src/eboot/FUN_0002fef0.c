/* HSTMATCH module=EBOOT.BIN start=0x0002fef0 end=0x0002ff04 symbol=FUN_0002fef0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Inner { char pad[24]; s32 *tbl; char pad2[16]; u16 n; } Inner;
typedef struct Obj { char pad[16]; Inner *inner; } Obj;
extern void FUN_0002fc08(s32 *t, u32 n, u32 x);
void FUN_0002fef0(Obj *self, u32 x)
{
    FUN_0002fc08(self->inner->tbl, self->inner->n, x);
}
