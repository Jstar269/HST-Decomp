/* HSTMATCH module=hstp_trans_main.prx start=0x0003cb60 end=0x0003cb70 symbol=FUN_0003cb60 lang=c99 */
/* Clone of src/eboot/FUN_0003cb20.c (hstclone.py tag hb4): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef struct Obj { char pad[2072]; void *a; void *b; } Obj;
extern void FUN_0003d250(void *o, u32 a, u32 b);
void FUN_0003cb60(Obj *self)
{
    FUN_0003d250(self->b, 2, 0);
}
