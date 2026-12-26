/* HSTMATCH module=EBOOT.BIN start=0x0003cadc end=0x0003cae8 symbol=FUN_0003cadc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef struct Obj { char pad[2072]; void *a; void *b; } Obj;
extern void FUN_0003d228(void *o, u32 a, u32 b);
void FUN_0003cadc(Obj *self, u32 x)
{
    FUN_0003d228(self->a, x, 0);
}
