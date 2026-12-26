/* HSTMATCH module=hstp_trans_main.prx start=0x00063190 end=0x000632d4 symbol=FUN_00063190 lang=c99 */
/* Reconstruction by an AI agent: port of rect_fade_set_000622d4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;

typedef struct Rect {
    float f0;                    /* 0: current x */
    float f4;                    /* 4: current y */
    float f8;                    /* 8: target x */
    float fc;                    /* 12: target y */
    float f10;                   /* 16: fade length */
    float f14;                   /* 20: fade remaining */
} Rect;

extern Rect DAT_003dabc0[];
extern const char DAT_00377024[];
extern const char DAT_00377064[];
extern const char DAT_00377070[];
extern void FUN_00062fa8(const char *, ...);
extern void FUN_0007a890(int idx, int w, int h, int fade);

void FUN_00063190(int idx, int w, int h, int fade)
{
    Rect *r;

    if (!(idx <= 31)) {
        FUN_00062fa8(DAT_00377024, DAT_00377070, DAT_00377064, 523);
        for (;;) {
        }
    }
    r = DAT_003dabc0 + idx;

    if (fade <= 0) {
        FUN_0007a890(idx, w, h, fade);
        r->f8 = (float)w;
        r->f0 = (float)w;
        r->fc = (float)h;
        r->f4 = (float)h;
        r->f14 = 0.0f;
    } else {
        if (r->f14 > 0.0f) {
            float k = 1.0f - r->f14 / r->f10;
            float cur = r->f0;

            r->f0 = cur + k * (r->f8 - cur);
            cur = r->f4;
            r->f4 = cur + k * (r->fc - cur);
        }
        r->f8 = (float)w / 128.0f;
        r->fc = (float)h / 128.0f;
        r->f14 = (float)fade;
        r->f10 = (float)fade;
    }
}
