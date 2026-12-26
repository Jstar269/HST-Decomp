/* HSTMATCH module=EBOOT.BIN start=0x0003cac8 end=0x0003cad4 symbol=FUN_0003cac8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef struct Obj { char pad[2072]; void *a; void *b; } Obj;
extern void FUN_0003d998(void *o, u32 a, u32 b);
void FUN_0003cac8(Obj *self, u32 x)
{
    FUN_0003d998(self->a, x, 0);
}
