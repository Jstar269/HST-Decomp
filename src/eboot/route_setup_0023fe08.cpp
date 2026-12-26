/* HSTMATCH module=EBOOT.BIN start=0x0023fe08 end=0x0023ff88 symbol=FUN_0023fe08 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane pilot-hst8-sonnet, claude-sonnet-5-5); exact match verified; names and types await human review. */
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
extern World *DAT_003402a0;
extern char DAT_002bc410[];
extern char DAT_002f83ec[];
extern char DAT_002f8400[];
extern "C" unsigned char FUN_001463f8(char *, int, Vec4 ***);
extern "C" void FUN_0023ff88(char *, ...);
extern "C" void FUN_0004d2cc(float, char *, char *);

extern "C" void FUN_0023fe08(Route *self, int a1, int a2, int a3, float f1, float f2, int a6, int a7)
{
    self->mode = a1;
    self->id = a2;
    self->arg = a3;
    self->f1 = f1;
    self->f2 = f2;
    self->base_angle = a6;
    self->jitter = a7;
    unsigned char ok = FUN_001463f8(DAT_003402a0->table, self->id, &self->source);
    if (ok == 0) {
        FUN_0023ff88(DAT_002f83ec, self->id);
    }
    if (self->mode == 3 || self->mode == 6) {
        FUN_0023ff88(DAT_002f8400, self->mode, self->source_aux);
    }
    int n;
    if (self->jitter == 0) {
        n = 0;
    } else {
        unsigned int r = DAT_003402a0->rng * 0x343fd + 0x269ec3;
        DAT_003402a0->rng = r;
        n = (int)((r >> 16) & 0x7fff) % self->jitter;
    }
    FUN_0004d2cc((float)(self->base_angle + n) * 0.017453292f, self->xform, DAT_002bc410);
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
