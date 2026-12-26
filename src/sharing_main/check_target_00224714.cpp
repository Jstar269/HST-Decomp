/* HSTMATCH module=hstp_trans_main.prx start=0x00224714 end=0x002248ac symbol=FUN_00224714 lang=c++ */
/* Clone of src/eboot/check_target_00215888.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

typedef unsigned char u8;

extern "C" {
extern PlayerTable *DAT_003e19f0;
extern Float4 DAT_003e1aa0;
extern float DAT_003e1aac;
extern void *DAT_003e1e84;

int FUN_000dfc74(void *obj, int arg);
void FUN_00022478(Float4 *out, const Float4 *base, const Float4 *in);
bool FUN_000aae88(PlayerObj *other, Float4 *in);
Float4 *FUN_0009575c(PlayerExt *arg);
void FUN_0002245c(Float4 *out, const Float4 *base, const Float4 *in);
}

static inline PlayerObj *get_other(PlayerTable *manager, int index)
{
    return manager->players[index];
}

extern "C" int FUN_00224714(PlayerObj *self) {
    if ((u8)FUN_000dfc74(DAT_003e1e84, 4) == 0) {
        Float4 *reference = DAT_003e1aac > 0.0f ? &DAT_003e1aa0 : 0;
        if (reference != 0 && self->unk144 == DAT_003e19f0->mode->unk230) {
            Float4 transformed;
            Float4 other_pos;
            Float4 product;
            Float4 delta;

            for (int i = 0; i < 4; i++) {
                PlayerObj *other = get_other(DAT_003e19f0, i);
                if (other == 0)
                    continue;
                if (self->unk144 == other->unk144)
                    continue;

                other_pos = other->pos;
                FUN_00022478(&product, reference, &other_pos);
                transformed = product;
                if (!FUN_000aae88(other, &transformed))
                    continue;

                FUN_0002245c(&delta, reference, FUN_0009575c(other->unk5bc));
                if (delta.x * delta.x + delta.z * delta.z <= 4.0f)
                    return 1;
            }
        }
    }

    return 0;
}

