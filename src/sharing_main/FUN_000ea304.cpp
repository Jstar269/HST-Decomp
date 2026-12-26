/* HSTMATCH module=hstp_trans_main.prx start=0x000ea304 end=0x000ea3d0 symbol=FUN_000ea304 lang=c++ */
/* Clone of src/eboot/FUN_000e56f0.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Vec4 {
    float x, y, z, w;
};

struct Res {
    virtual ~Res();
    virtual void m1();
    char pad4[0x61 - 4];
    unsigned char f61;
    char pad62[0x74 - 0x62];
    float f74;
    char pad78[0xa0 - 0x78];
    float fa0, fa4, fa8, fac, fb0;

    bool IsDead() const {
        return f74 <= 0.0f && !f61;
    }
};

struct Obj {
    char pad[0x48];
    Res *f48;
    int f4c;
    float f50, f54, f58, f5c;
    char pad60[0x70 - 0x60];
    Vec4 f70;
};

extern "C" {
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
}

extern "C" void FUN_000ea304(Obj *self)
{
    if (self->f48 != 0) {
        if (self->f48->IsDead()) {
            if (self->f48 != 0) {
                delete self->f48;
                self->f48 = 0;
            }
            return;
        }
        float r = FUN_00022e6c(FUN_00022500(&self->f70, &self->f70));
        Res *o = self->f48;
        o->fa0 = self->f50;
        o->fa4 = self->f54;
        o->fa8 = self->f58;
        o->fac = self->f5c;
        o->fb0 = r;
    }
}
