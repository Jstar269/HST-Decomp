/* HSTMATCH module=hstp_trans_main.prx start=0x0029c450 end=0x0029c550 symbol=FUN_0029c450 lang=c99 */
/* Clone of src/eboot/lobby_enter_state_0028ac5c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/effect_source.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Mat4Rows { Vec4 r0, r1, r2, r3; } Mat4Rows;

/* Game object: only the words read here are named. */
typedef struct GameCtx {
    char pad00[0xcc];
    int unkcc;                  /* 0xcc */
    int unkd0;                  /* 0xd0 */
    char padd4[0x17c - 0xd4];
    int unk17c;                 /* 0x17c */
} GameCtx;

extern void FUN_001d5014(void *ctx, int a, int b, int c, int d, int e);
extern void FUN_0029c5b8(void);
extern void FUN_00055d60(Mat4Rows *buf, ModelHolder *src, int mode);
extern void FUN_0029d9cc(int ctx, char *obj, Vec4 *vec, float value);
extern void FUN_0023c838(int a, int b, int c, int d);
extern int FUN_00014a40(char *text);
extern void FUN_001c0984(void *ctx, char *text);
extern GameCtx *DAT_003f344c;
extern char DAT_003eaad8[];

/* Starts the effect: already started -> notify the game; otherwise bind the holder's matrix position and node value, mark started, and play the named sound if there is one. */
void FUN_0029c450(EffectSource *self)
{
    if (self->started != 0) {
        FUN_001d5014(DAT_003f344c, -1, -1, self->unka8, 0, 0);
    } else {
        FUN_0029c5b8();
        ModelHolder *holder = self->modelA;
        ModelNode *node = holder->node;
        float value;
        if (node != 0)
            value = node->item->value;
        else
            value = 0.0f;
        Vec4 v;
        Mat4Rows buf;
        FUN_00055d60(&buf, holder, self->effect);
        v = buf.r3;
        FUN_0029d9cc(DAT_003f344c->unk17c, self->unk80, &v, value);
        self->started = 1;
        FUN_0023c838(DAT_003f344c->unkcc, DAT_003f344c->unkd0,
                     self->unk88, 1);
        if (FUN_00014a40(self->name) != 0)
            FUN_001c0984(DAT_003eaad8, self->name);
    }
}
