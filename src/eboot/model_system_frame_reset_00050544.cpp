/* HSTMATCH module=EBOOT.BIN start=0x00050544 end=0x000507b0 symbol=FUN_00050544 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane ol3); exact match verified; names and types await human review. */
/* Checks the graphics state for errors, clears the four frame counters and sets both matrices to the identity. */
struct Vec4 {
    float x, y, z, w;
};
struct Matrix {
    Vec4 r0, r1, r2, r3;
};
struct ModelSystem {
    char pad0[0x1a010];
    int count10; /* 0x1a010 */
    int count14;
    int count18;
    int count1c;
    Matrix view;       /* 0x1a020 */
    Matrix projection; /* 0x1a060 */
};
extern "C" {
extern char DAT_00311170[];
extern const char DAT_002d0a6c[]; /* "i3d.cpp" */
extern const char DAT_002d0d40[];
extern Matrix DAT_002bc410; /* identity */
int FUN_00039fc4(ModelSystem *self);
void FUN_0004f010(char *log, int code, const char *file, int line, const char *text);
void FUN_000507b0(ModelSystem *self, float value);
}

extern "C" void FUN_00050544(ModelSystem *self)
{
    int code = FUN_00039fc4(self);
    if (code != 0)
        FUN_0004f010(DAT_00311170, code, DAT_002d0a6c, 0x74d, DAT_002d0d40);
    self->count10 = 0;
    self->count14 = 0;
    self->count18 = 0;
    self->count1c = 0;
    self->view = DAT_002bc410;
    self->projection = DAT_002bc410;
    FUN_000507b0(self, 0.0f);
}
