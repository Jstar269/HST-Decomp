/* HSTMATCH module=hstp_trans_main.prx start=0x0024ffa0 end=0x00250190 symbol=FUN_0024ffa0 lang=c++ */
/* Reconstruction by an AI agent: port of route_setup_0023fe08.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_003a0d74[];
extern const char DAT_003a0de0[];
extern const char DAT_003a0dac[];
extern "C" void FUN_00250190(const char *, ...);
extern const char DAT_003a0da0[];
struct Vec4 {
    float x, y, z, w;
};
struct Route {
    char pad0[0x220];
    char xform[0x30];
    Vec4 v250;
    char pad1[0x20];
    Vec4 v280;
    Vec4 v290;
    Vec4 **source;
    int source_aux;
    int pad2;
    int mode;
    int id;
    int arg;
    float f1;
    float f2;
    int base_angle;
    int jitter;
};
struct World {
    char pad0[0x40];
    char table[1];
    char pad1[0x1360 - 0x41];
    int rng;
};
extern World *DAT_003e95e0;
extern char DAT_002cc260[];
extern char DAT_003a0d60[];
extern char DAT_003a0dc0[];
extern "C" unsigned char FUN_00151ce0(char *, int, Vec4 ***);

extern "C" void FUN_0004d644(float, char *, char *);

extern "C" void FUN_0024ffa0(Route *self, int a1, int a2, int a3, float f1, float f2, int a6, int a7)
{
    self->mode = a1;
    self->id = a2;
    self->arg = a3;
    self->f1 = f1;
    self->f2 = f2;
    self->base_angle = a6;
    self->jitter = a7;
    unsigned char ok = FUN_00151ce0(DAT_003e95e0->table, self->id, &self->source);
    if (ok == 0) {
        FUN_00250190(DAT_003a0d60, self->id);
        if (!(ok)) { FUN_00250190(DAT_003a0d74, DAT_003a0da0, DAT_003a0dac, 595); for (;;) {} }
    }
    if (self->mode == 3 || self->mode == 6) {
        FUN_00250190(DAT_003a0dc0, self->mode, self->source_aux);
        if (!((unsigned)self->source_aux > 3)) { FUN_00250190(DAT_003a0d74, DAT_003a0de0, DAT_003a0dac, 600); for (;;) {} }
    }
    int n;
    if (self->jitter == 0) {
        n = 0;
    } else {
        unsigned int r = DAT_003e95e0->rng * 0x343fd + 0x269ec3;
        DAT_003e95e0->rng = r;
        n = (int)((r >> 16) & 0x7fff) % self->jitter;
    }
    FUN_0004d644((float)(self->base_angle + n) * 0.017453292f, self->xform, DAT_002cc260);
    Vec4 *v = *self->source;
    self->v280.x = v->x;
    self->v280.y = v->y;
    self->v280.z = v->z;
    self->v280.w = v->w;
    self->v290.x = self->v280.x;
    self->v290.y = self->v280.y;
    self->v290.z = self->v280.z;
    self->v290.w = self->v280.w;
    self->v250.x = self->v280.x;
    self->v250.y = self->v280.y;
    self->v250.z = self->v280.z;
    self->v250.w = self->v280.w;
}
