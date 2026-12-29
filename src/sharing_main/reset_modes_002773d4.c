/* HSTMATCH module=hstp_trans_main.prx start=0x002773d4 end=0x002774e4 symbol=FUN_002773d4 lang=c99 */
/* Clone of src/eboot/reset_modes_002664cc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/mover.h"

extern void FUN_000587ac(void *p, int a1, int a2, float f);
extern void FUN_00059ac0(void *p, int a1, int a2);
extern void FUN_00059c1c(void *p, int a1, float f);
extern void FUN_0005ff00(void *p, float f);
extern void FUN_00059d68(void *p, int a1);

static inline void ModeA_002773d4(MoverBody *body, int x)
{
    FUN_000587ac(body, 0, x, 0.0f);
}

static inline void ModeB_002773d4(MoverBody *body, int y)
{
    FUN_00059ac0(body, y, -1);
    body->unkc0 = y;
}

static inline void ModeC_002773d4(MoverBody *body)
{
    FUN_00059c1c(body, -1, 0.0f);
    FUN_0005ff00(body, 0.0f);
}

static inline void ModeD_002773d4(MoverBody *body)
{
    FUN_00059d68(body, -1);
    body->unkd0 = body->unkc4;
}

/* Resets all four modes of the body, and of the second body when there is one. */
void FUN_002773d4(Mover *self, int x, int y)
{
    ModeA_002773d4(self->body, x);
    ModeB_002773d4(self->body, y);
    ModeC_002773d4(self->body);
    ModeD_002773d4(self->body);
    if (self->body2 == 0)
        return;
    ModeA_002773d4(self->body2, x);
    ModeB_002773d4(self->body2, y);
    ModeC_002773d4(self->body2);
    ModeD_002773d4(self->body2);
}
