/* HSTMATCH module=hstp_trans_main.prx start=0x0003cb70 end=0x0003cb78 symbol=FUN_0003cb70 lang=c99 */
/* Clone of src/eboot/FUN_0003cb00.c (hstclone.py tag hb4): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef struct Obj { char pad[2072]; void *a; void *b; } Obj;
extern void FUN_0003d2a4(void *o, u32 a);
void FUN_0003cb70(Obj *self, u32 x)
{
    FUN_0003d2a4(self->b, x);
}
