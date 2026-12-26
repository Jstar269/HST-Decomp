/* HSTMATCH module=hstp_trans_main.prx start=0x00264d80 end=0x00264fd0 symbol=FUN_00264d80 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
struct Name_00264d80 { char s[16]; };
struct Sprite_00264d80 { char pad_00[0xc4]; float alpha; char pad_c8[8]; float shown; };
struct Actor_00264d80 { char pad_00[0x1b4]; int id; };
struct Owner_00264d80 { char pad_00[0x50]; Actor_00264d80 *actor; char pad_54[0x58 - 0x54]; void *main; char pad_5c[0x64 - 0x5c]; Sprite_00264d80 *extra; };
struct Info_00264d80 { char pad_00[0x24]; unsigned char alt; char pad_25[0x66 - 0x25]; unsigned char side; };
struct Slot_00264d80 { char pad_00[0x18]; Info_00264d80 info; char pad_7f[0x120 - 0x7f]; };
struct Self_00264d80 { char pad_00[0x5c]; unsigned char wide[4]; };
extern "C" Slot_00264d80 DAT_003eaaf0[];
extern "C" Owner_00264d80 *DAT_003f468c[];
extern "C" Name_00264d80 *DAT_003f3acc;
extern "C" void FUN_00058090(void *, int, const char *, int);
extern "C" void FUN_00058250(void *, int, bool);
extern "C" void FUN_00093d10(Owner_00264d80 *, int, int, int, float);
extern "C" void FUN_000938e0(Owner_00264d80 *, int);
extern "C" void FUN_000587ac(void *, int, int, float);
extern "C" void FUN_00059ac0(void *, int, int);
extern "C" void FUN_00059ba8(void *, int, float);
extern "C" void FUN_00059c1c(void *, int, float);
extern "C" void FUN_0005ff00(void *, float);
extern "C" void FUN_00059d68(void *, int);
extern "C" void FUN_00264d80(Self_00264d80 *self, int index)
{
    Info_00264d80 *info = &DAT_003eaaf0[index].info;
    Owner_00264d80 **owner = &DAT_003f468c[index];
    int id = (*owner)->actor ? (*owner)->actor->id : 0;
    bool side;
    const char *first;
    const char *second;
    if (id >= 15) {
        if (!info->alt) {
            first = DAT_003f3acc[30].s;
            second = DAT_003f3acc[31].s;
        } else {
            first = DAT_003f3acc[32].s;
            second = DAT_003f3acc[33].s;
        }
        self->wide[index] = 1;
        side = info->side == 2;
    } else {
        first = DAT_003f3acc[id].s;
        second = DAT_003f3acc[id + 15].s;
        self->wide[index] = 0;
        side = DAT_003eaaf0[index].info.side == 2;
    }
    FUN_00058090((*owner)->main, 0, first, 1);
    FUN_00058090((*owner)->main, 1, second, 1);
    FUN_00058250((*owner)->main, 0, side);
    FUN_00058250((*owner)->main, 1, side);
    FUN_00093d10(*owner, 0, 1, 0, -1.0f);
    FUN_000938e0(*owner, -1);
    Sprite_00264d80 *extra = (*owner)->extra;
    if (extra) {
        FUN_00058090(extra, 0, first, 1);
        FUN_00058090(extra, 1, second, 1);
        FUN_00058250(extra, 0, side);
        FUN_00058250(extra, 1, side);
        FUN_000587ac(extra, 0, 0, 0.0f);
        FUN_00059ac0(extra, 1, -1);
        FUN_00059ba8(extra, -1, 1.0f);
        extra->alpha = 1.0f;
        FUN_00059c1c(extra, -1, -1.0f);
        FUN_0005ff00(extra, -1.0f);
        FUN_00059d68(extra, -1);
        extra->shown = extra->alpha;
    }
}
