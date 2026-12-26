/* HSTMATCH module=EBOOT.BIN start=0x00215888 end=0x00215a20 symbol=FUN_00215888 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/player_slot.h"

typedef unsigned char u8;

extern "C" {
extern PlayerTable *DAT_003386b0;
extern Float4 DAT_00338760;
extern float DAT_0033876c;
extern void *DAT_00338b44;

int FUN_000dbc54(void *obj, int arg);
void FUN_00022450(Float4 *out, const Float4 *base, const Float4 *in);
bool FUN_000a8494(PlayerObj *other, Float4 *in);
Float4 *FUN_00093838(PlayerExt *arg);
void FUN_00022434(Float4 *out, const Float4 *base, const Float4 *in);
}

static inline PlayerObj *get_other(PlayerTable *manager, int index)
{
    return manager->players[index];
}

extern "C" int FUN_00215888(PlayerObj *self) {
    if ((u8)FUN_000dbc54(DAT_00338b44, 4) == 0) {
        Float4 *reference = DAT_0033876c > 0.0f ? &DAT_00338760 : 0;
        if (reference != 0 && self->unk144 == DAT_003386b0->mode->unk230) {
            Float4 transformed;
            Float4 other_pos;
            Float4 product;
            Float4 delta;

            for (int i = 0; i < 4; i++) {
                PlayerObj *other = get_other(DAT_003386b0, i);
                if (other == 0)
                    continue;
                if (self->unk144 == other->unk144)
                    continue;

                other_pos = other->pos;
                FUN_00022450(&product, reference, &other_pos);
                transformed = product;
                if (!FUN_000a8494(other, &transformed))
                    continue;

                FUN_00022434(&delta, reference, FUN_00093838(other->unk5bc));
                if (delta.x * delta.x + delta.z * delta.z <= 4.0f)
                    return 1;
            }
        }
    }

    return 0;
}

