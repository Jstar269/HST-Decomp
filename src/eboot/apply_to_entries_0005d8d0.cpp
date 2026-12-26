/* HSTMATCH module=EBOOT.BIN start=0x0005d8d0 end=0x0005d98c symbol=FUN_0005d8d0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
struct Self {
    int pad;
    void **f4;
    unsigned f8;
};
extern "C" void FUN_0005d100(void *, void *, void *, void *, void *, void *, void *);

extern "C" void FUN_0005d8d0(Self *self, void *a, void *b, void *c, void *d, void *e, void *f)
{
    for (int i = 0; i < self->f8; ++i)
        FUN_0005d100(self->f4[i], a, b, c, d, e, f);
}
