/* HSTMATCH module=hstp_trans_main.prx start=0x0011e968 end=0x0011eab8 symbol=FUN_0011e968 lang=c++ */
/* Reconstruction by an AI agent: port of push_cmd_00114190.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: goto to the shared fallback. */
typedef struct { int a, b, c, d; } Cmd;
typedef struct { float v[4]; } V4;
struct Tag {};

struct Sprite {
    char pad00[0x0e];
    unsigned short flags; /* 0x0e */
};

struct SpriteHolder {
    char pad00[0x10];
    Sprite **sprites;     /* 0x10 */
    int spriteNum;        /* 0x14 */
};

struct CmdQueue {
    char pad00[0x54];
    SpriteHolder *holder; /* 0x54 */
    char pad58[0x10];
    int state;            /* 0x68 */
    unsigned int flags;   /* 0x6c */
    char pad70[0x1c];
    V4 *data;             /* 0x8c */
    unsigned int count;   /* 0x90 */
    unsigned int capacity;/* 0x94 */
};

extern "C" {
extern const char DAT_002d0050[];
extern const char DAT_002d005c[];
extern const char DAT_002d0090[];
extern void FUN_00110f4c(const char *, ...);
extern void FUN_0011eab8(CmdQueue *, int, int, int, unsigned);
extern void FUN_00120f78(V4 **, V4 *, Tag);
}

inline void Grow(V4 **v, V4 *x, const Tag &t) { FUN_00120f78(v, x, t); }

extern "C" void FUN_0011e968(CmdQueue *param_1, int param_2, int param_3, int param_4, unsigned param_5)
{
    Cmd tmp;
    char *p;
    int n;
    V4 *dst;

    switch (param_2) {
    case 6:
        param_5 |= 0xd;
        break;
    }
    if ((param_5 & 1) == 0)
        goto fallback;
    if (!(param_1->holder->spriteNum > 0)) {
        FUN_00110f4c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {
        }
    }
    if ((param_1->holder->sprites[0]->flags & 3) != 0) {
        if (param_1->count == 0)
            goto fallback;
    }
    if (param_1->state != 1 || (param_1->flags & 2) != 0)
        goto fallback;
    p = (char *)&tmp;
    n = 16;
    if (p != 0) {
        do {
            *p++ = 0;
        } while (--n);
    }
    tmp.a = param_2;
    tmp.b = param_3;
    tmp.c = param_4;
    tmp.d = param_5;
    if (param_1->count < param_1->capacity) {
        V4 *data = param_1->data;
        unsigned count = param_1->count;
        dst = data + count;
        if (dst != 0)
            *dst = *(V4 *)&tmp;
        param_1->count = param_1->count + 1;
        return;
    }
    Grow(&param_1->data, (V4 *)&tmp, Tag());
    return;
fallback:
    FUN_0011eab8(param_1, param_2, param_3, param_4, param_5);
}
