/* HSTMATCH module=hstp_trans_main.prx start=0x0010c984 end=0x0010cb60 symbol=FUN_0010c984 lang=c99 */
/* Reconstruction by an AI agent: port of curve_sample_00106cb0.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d1460[];
extern const char DAT_002d1444[];
extern const char DAT_002d1438[];
extern void FUN_0010532c(const char *, ...);
typedef struct {
    short x, y, z, w;
} Entry;

typedef struct {
    int count;
    Entry *entries;
} Curve;

typedef struct {
    char pad0[8];
    int w;
    int h;
    char pad1[0x54 - 0x10];
    Curve *curve;
} Obj;

static inline Curve *CheckedCurve(Curve *curve, int idx)
{
    if (!(idx + 1 >= 1 && idx + 1 < curve->count)) { FUN_0010532c(DAT_002d1460, DAT_002d1444, DAT_002d1438, 57); for (;;) {} }
    return curve;
}

int FUN_0010c984(Obj *obj, int idx, float *a, float *b, float *c, float *d)
{
    int ret = 1;

    if (idx < 0 || obj->curve->count < 2) {
        *a = 0.0f;
        *b = 0.0f;
        *c = (float)obj->w;
        *d = (float)obj->h;
    } else if (idx + 1 >= obj->curve->count) {
        *a = 0.0f;
        *b = 0.0f;
        *c = (float)obj->w;
        *d = (float)obj->h;
        ret = 0;
    } else {
        *a = (float)CheckedCurve(obj->curve, idx)->entries[idx].x;
        *b = (float)CheckedCurve(obj->curve, idx)->entries[idx].y;
        *c = (float)(CheckedCurve(obj->curve, idx)->entries[idx].z + 1);
        *d = (float)(CheckedCurve(obj->curve, idx)->entries[idx].w + 1);
    }
    return ret;
}
