/* HSTMATCH module=EBOOT.BIN start=0x0003cb48 end=0x0003cb50 symbol=FUN_0003cb48 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef struct Obj { char pad[2072]; void *a; void *b; } Obj;
extern void FUN_0003d27c(void *o, u32 a);
void FUN_0003cb48(Obj *self, u32 x)
{
    FUN_0003d27c(self->b, x);
}
