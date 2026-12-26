/* HSTMATCH module=hstp_trans_main.prx start=0x0018fe90 end=0x00190074 symbol=FUN_0018fe90 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_00190074(const char *, ...);
extern "C" const char DAT_00387fc0[], DAT_00387fec[], DAT_00387ff8[], DAT_00387fb4[];
extern "C" const char *DAT_00387e64;
struct Config_0018fe90 { char pad_00[0x43]; unsigned char alt; };
struct Self_0018fe90 { int unk0; void *label; char pad_08[0x1744 - 8]; char text[2048]; };
extern "C" Config_0018fe90 *FUN_00177e98();
extern "C" const char *FUN_0020d1e0(int, int, int);
extern "C" const char *FUN_0020d3d0(int);
extern "C" int FUN_00014a40(const char *);
extern "C" void *FUN_00000a90(unsigned);
extern "C" void FUN_000149a8(char *, const char *);
extern "C" int FUN_000143b0(char *, const char *, ...);
extern "C" int FUN_00014934(const char *, const char *);
extern "C" void FUN_0011988c(void *, const char *, int);
extern "C" void FUN_000009e4(void *);
extern "C" void FUN_0018fe90(Self_0018fe90 *self, int number, int first, int set)
{
    const char *unit;
    if (set) {
        if (FUN_00177e98()->alt)
            unit = FUN_0020d1e0(18, 26, 1);
        else
            unit = FUN_0020d1e0(18, 24, 0);
    } else {
        unit = FUN_0020d1e0(18, 24, 3);
    }
    if (!unit) {
        FUN_00190074(DAT_00387fc0, DAT_00387fec, DAT_00387ff8, 2636);
        for (;;) {}
    }
    const char *value = FUN_0020d1e0(13, 0, number);
    const char *suffix = FUN_0020d3d0(number);
    FUN_00014a40(DAT_00387e64);
    FUN_00014a40(value);
    FUN_00014a40(unit);
    FUN_00014a40(suffix);
    char *old = (char *)FUN_00000a90(2048);
    FUN_000149a8(old, self->text);
    if (first) {
        FUN_000143b0(self->text, DAT_00387fb4, unit, DAT_00387e64, value, DAT_00387e64, suffix);
        if (FUN_00014934(old, self->text) == 0)
            FUN_0011988c(self->label, self->text, 0);
        else
            FUN_0011988c(self->label, self->text, 1);
    } else {
        FUN_000143b0(self->text, DAT_00387fb4, value, DAT_00387e64, suffix, DAT_00387e64, unit);
        FUN_0011988c(self->label, self->text, 1);
    }
    if (old)
        FUN_000009e4(old);
}
