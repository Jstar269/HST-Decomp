/* HSTMATCH module=EBOOT.BIN start=0x0023fe08 end=0x0023ff88 symbol=FUN_0023fe08 lang=c99 */
struct Globals0023fe08 {
    char pad0[0x40];
    char blk40[0x1320];
    unsigned int seed1360;
};
struct Self0023fe08 {
    char pad000[0x220];
    char b220[0x30];
    float v250[4];
    char pad260[0x20];
    float v280[4];
    float v290[4];
    float **p2a0;
    int i2a4;
    int pad2a8;
    int a1f;
    int a2f;
    int a3f;
    float f1f;
    float f2f;
    int a6f;
    int a7f;
};
extern struct Globals0023fe08 *DAT_003402a0;
extern char DAT_002bc410[];
extern char DAT_002f83ec[];
extern char DAT_002f8400[];
extern char FUN_001463f8(int, int, int);
extern void FUN_0023ff88(char *, ...);
extern void FUN_0004d2cc(float, char *, char *);

void FUN_0023fe08(struct Self0023fe08 *self, int a1, int a2, int a3, float f1, float f2, int a6, int a7)
{
    unsigned char ok;
    int n;
    unsigned int r;
    float *v;

    self->a1f = a1;
    self->a2f = a2;
    self->a3f = a3;
    self->f1f = f1;
    self->f2f = f2;
    self->a6f = a6;
    self->a7f = a7;
    ok = FUN_001463f8((int)&DAT_003402a0->blk40, self->a2f, (int)&self->p2a0);
    if (ok == 0)
        FUN_0023ff88(DAT_002f83ec, self->a2f);
    if (self->a1f == 3 || self->a1f == 6)
        FUN_0023ff88(DAT_002f8400, self->a1f, self->i2a4);
    if (self->a7f != 0) {
        r = DAT_003402a0->seed1360 * 0x343fd + 0x269ec3;
        DAT_003402a0->seed1360 = r;
        n = ((r >> 16) & 0x7fff) % self->a7f;
    } else {
        n = 0;
    }
    FUN_0004d2cc((float)(self->a6f + n) * 0.017453292f, self->b220, DAT_002bc410);
    v = *self->p2a0;
    self->v280[0] = v[0];
    self->v280[1] = v[1];
    self->v280[2] = v[2];
    self->v280[3] = v[3];
    self->v290[0] = self->v280[0];
    self->v290[1] = self->v280[1];
    self->v290[2] = self->v280[2];
    self->v290[3] = self->v280[3];
    self->v250[0] = self->v280[0];
    self->v250[1] = self->v280[1];
    self->v250[2] = self->v280[2];
    self->v250[3] = self->v280[3];
}
// near miss from lane pilot-hst8-haiku (unreviewed)
