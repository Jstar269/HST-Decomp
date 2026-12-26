/* HSTMATCH module=hstp_trans_main.prx start=0x0025d078 end=0x0025d660 symbol=FUN_0025d078 lang=c++ */
/* Clone of src/eboot/emit_gimmick_effects_0024ce70.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct CVec {
    float x, y, z, w;
    CVec() {}
    CVec(const CVec &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));
struct Mat4 {
    CVec r0, r1, r2, r3;
    Mat4() {}
    Mat4(const Mat4 &m) : r0(m.r0), r1(m.r1), r2(m.r2), r3(m.r3) {}
};
struct Model {
    char pad0[0x30];
    Mat4 matrix;
    char pad70[0x94];
    float frame;
};
struct Gimmick {
    char pad0[0x50];
    Model model;
    char pad160[0xac];
    int mode;
    char pad210[0x44];
    unsigned char disabled;
    char pad255[0x3];
    int bone[3];
};
struct Effects {
    char pad0[0x44];
    void *owner;
};
struct Game {
    char pad0[0x90];
    Effects *effects;
};

extern "C" {
extern const Mat4 DAT_002cc260;
extern Game *DAT_003e19f0;
Mat4 FUN_00055d60(Model *, int);
void FUN_000d2350(void *, Mat4 *, int, float, float, int, float);
}
extern "C" void FUN_0025d078(Gimmick *p)
{
    Mat4 m = DAT_002cc260;
    int frame = (int)p->model.frame;
    void *owner = DAT_003e19f0->effects->owner;
    if (p->mode == 1 && !p->disabled) {
        if (frame == 5) {
            m = p->model.matrix;
            m.r3 = FUN_00055d60(&p->model, p->bone[0]).r3;
            FUN_000d2350(owner, &m, 0x209, 3500.0f, 1.0f, 1, 0.0f);
        }
        if (frame == 44) {
            m = p->model.matrix;
            m.r3 = FUN_00055d60(&p->model, p->bone[1]).r3;
            FUN_000d2350(owner, &m, 0x209, 3500.0f, 1.0f, 1, 0.0f);
        }
        if (frame >= 8 && frame < 48) {
            m = p->model.matrix;
            m.r3 = FUN_00055d60(&p->model, p->bone[2]).r3;
            FUN_000d2350(owner, &m, 0x208, 3500.0f, 1.0f, 1, 0.0f);
        }
    } else if (p->mode == 4) {
        if (frame == 3 || frame == 6) {
            m = p->model.matrix;
            m.r3 = FUN_00055d60(&p->model, p->bone[0]).r3;
            FUN_000d2350(owner, &m, 0x1fa, 3500.0f, 1.0f, 1, 0.0f);
        }
    } else if (p->mode == 2 && frame == 13) {
        m = p->model.matrix;
        m.r3 = FUN_00055d60(&p->model, p->bone[0]).r3;
        FUN_000d2350(owner, &m, 0x20b, 3500.0f, 1.0f, 1, 0.0f);
    }
}