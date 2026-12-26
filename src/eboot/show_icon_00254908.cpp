/* HSTMATCH module=EBOOT.BIN start=0x00254908 end=0x00254b58 symbol=FUN_00254908 lang=c++ */
/* Reconstruction by an AI agent: port of show_icon_00264d80.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Name_00264d80 { char s[16]; };
struct Sprite_00264d80 { char pad_00[0xc4]; float alpha; char pad_c8[8]; float shown; };
struct Actor_00264d80 { char pad_00[0x1b4]; int id; };
struct Owner_00264d80 { char pad_00[0x50]; Actor_00264d80 *actor; char pad_54[0x58 - 0x54]; void *main; char pad_5c[0x64 - 0x5c]; Sprite_00264d80 *extra; };
struct Info_00264d80 { char pad_00[0x24]; unsigned char alt; char pad_25[0x66 - 0x25]; unsigned char side; };
struct Slot_00264d80 { char pad_00[0x18]; Info_00264d80 info; char pad_7f[0x120 - 0x7f]; };
struct Self_00264d80 { char pad_00[0x5c]; unsigned char wide[4]; };
extern "C" Slot_00264d80 DAT_003417b8[];
extern "C" Owner_00264d80 *DAT_0034b340[];
extern "C" Name_00264d80 *DAT_0034a79c;
extern "C" void FUN_0005743c(void *, int, const char *, int);
extern "C" void FUN_000575fc(void *, int, bool);
extern "C" void FUN_00092078(Owner_00264d80 *, int, int, int, float);
extern "C" void FUN_00091c48(Owner_00264d80 *, int);
extern "C" void FUN_00057b58(void *, int, int, float);
extern "C" void FUN_00058ddc(void *, int, int);
extern "C" void FUN_00058ec4(void *, int, float);
extern "C" void FUN_00058f38(void *, int, float);
extern "C" void FUN_0005f110(void *, float);
extern "C" void FUN_00059084(void *, int);
extern "C" void FUN_00254908(Self_00264d80 *self, int index)
{
    Info_00264d80 *info = &DAT_003417b8[index].info;
    Owner_00264d80 **owner = &DAT_0034b340[index];
    int id = (*owner)->actor ? (*owner)->actor->id : 0;
    bool side;
    const char *first;
    const char *second;
    if (id >= 15) {
        if (!info->alt) {
            first = DAT_0034a79c[30].s;
            second = DAT_0034a79c[31].s;
        } else {
            first = DAT_0034a79c[32].s;
            second = DAT_0034a79c[33].s;
        }
        self->wide[index] = 1;
        side = info->side == 2;
    } else {
        first = DAT_0034a79c[id].s;
        second = DAT_0034a79c[id + 15].s;
        self->wide[index] = 0;
        side = DAT_003417b8[index].info.side == 2;
    }
    FUN_0005743c((*owner)->main, 0, first, 1);
    FUN_0005743c((*owner)->main, 1, second, 1);
    FUN_000575fc((*owner)->main, 0, side);
    FUN_000575fc((*owner)->main, 1, side);
    FUN_00092078(*owner, 0, 1, 0, -1.0f);
    FUN_00091c48(*owner, -1);
    Sprite_00264d80 *extra = (*owner)->extra;
    if (extra) {
        FUN_0005743c(extra, 0, first, 1);
        FUN_0005743c(extra, 1, second, 1);
        FUN_000575fc(extra, 0, side);
        FUN_000575fc(extra, 1, side);
        FUN_00057b58(extra, 0, 0, 0.0f);
        FUN_00058ddc(extra, 1, -1);
        FUN_00058ec4(extra, -1, 1.0f);
        extra->alpha = 1.0f;
        FUN_00058f38(extra, -1, -1.0f);
        FUN_0005f110(extra, -1.0f);
        FUN_00059084(extra, -1);
        extra->shown = extra->alpha;
    }
}
