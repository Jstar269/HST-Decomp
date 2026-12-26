/* HSTMATCH module=hstp_trans_main.prx start=0x0005e6ec end=0x0005e7a8 symbol=FUN_0005e6ec lang=c++ */
/* Clone of src/eboot/apply_to_entries_0005d8d0.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
struct Self {
    int pad;
    void **f4;
    unsigned f8;
};
extern "C" void FUN_0005dfec(void *, void *, void *, void *, void *, void *, void *);

extern "C" void FUN_0005e6ec(Self *self, void *a, void *b, void *c, void *d, void *e, void *f)
{
    for (int i = 0; i < self->f8; ++i)
        FUN_0005dfec(self->f4[i], a, b, c, d, e, f);
}
