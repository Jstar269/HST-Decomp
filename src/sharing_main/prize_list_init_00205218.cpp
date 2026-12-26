/* HSTMATCH module=hstp_trans_main.prx start=0x00205218 end=0x00205bb0 symbol=FUN_00205218 lang=c++ rodata=0x002d956c */
/* Reconstruction by an AI agent: port of prize_list_init_001f6bec.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/save_record.h"

/* One prize shown after the match. */
struct Prize {
    int kind;
    int id;
    unsigned char shown;
    Prize() : kind(127), id(-1), shown(0) {}
};

struct ResultFlow {
    char pad0000[0x521];
    unsigned char hasPrizes;            /* 0x0521 */
    char pad0522[0x59d - 0x522];
    unsigned char gotPrize;             /* 0x059d */
    char pad059e[0x5af - 0x59e];
    unsigned char hasCourse;            /* 0x05af */
    unsigned char hasExtras;            /* 0x05b0 */
    char pad05b1[0x12e0 - 0x5b1];
    Prize prizes[10];                   /* 0x12e0 */
    int prizeCount;                     /* 0x1358 */
    int unk135c;
    char pad1360[8];
    SaveRecord *before;                 /* 0x1368 the record as it was before the prizes */
};

/* Set-up of the match that was played. */
struct MatchSetup {
    char pad000[0x14];
    unsigned char course;               /* 0x014 */
    char pad015[0x13a - 0x15];
    short extraId1;                     /* 0x13a */
    short extraId2;
    short extraId3a;
    short extraId3b;
    char pad142[0x4fa - 0x142];
    unsigned char prizeKind[3];         /* 0x4fa */
    char pad4fd;
    short prizeId[3];                   /* 0x4fe */
};

extern "C" {
extern MatchSetup DAT_003eaaf0;
void *FUN_00000bcc(unsigned size);
SaveRecord *FUN_001cc1a4(void *);
SaveRecord *FUN_00177d4c(void);
int FUN_001cdb3c(SaveRecord *, int);
void FUN_002092cc(ResultFlow *, int, int, int);
}

/* Remember the player record and list the prizes that the player does not own yet. */
extern "C" void FUN_00205218(ResultFlow *self, bool demo)
{
    self->prizeCount = 0;
    self->unk135c = 0;
    for (int i = 0; i < 10; i++) {
        self->prizes[i].kind = 127;
        self->prizes[i].id = -1;
        self->prizes[i].shown = 0;
    }
    if (self->before == 0) {
        void *mem = FUN_00000bcc(sizeof(SaveRecord));
        if (mem != 0)
            mem = FUN_001cc1a4(mem);
        self->before = (SaveRecord *)mem;
    }
    *self->before = *FUN_00177d4c();
    if (demo) {
        self->gotPrize = 1;
        FUN_002092cc(self, 1, 73, 0);
        FUN_002092cc(self, 2, 128, 0);
        FUN_002092cc(self, 3, 51, 0);
        FUN_002092cc(self, 4, 10, 0);
        FUN_002092cc(self, 5, 1, 0);
    } else {
        SaveRecord *record = FUN_00177d4c();
        if (self->hasPrizes) {
            for (int i = 0; i < 3; i++) {
                bool isNew;
                int kind = DAT_003eaaf0.prizeKind[i];
                int id = DAT_003eaaf0.prizeId[i];
                isNew = false;
                switch (kind) {
                case 1:
                    if (!SAVE_IS_OWNED(*record->Flag1(id)))
                        isNew = true;
                    break;
                case 2:
                    if (!SAVE_IS_OWNED(*record->Flag2(id)))
                        isNew = true;
                    break;
                case 3:
                    if (!SAVE_IS_OWNED(*record->Flag3(id)))
                        isNew = true;
                    break;
                case 4:
                    if (!SAVE_IS_OWNED(*record->Pair(id)))
                        isNew = true;
                    break;
                case 5:
                    if (!SAVE_IS_OWNED(*record->Flag5(id)))
                        isNew = true;
                    break;
                case 6:
                    if (!SAVE_IS_OWNED(*record->Flag6(id)))
                        isNew = true;
                    break;
                case 7:
                    if (!SAVE_IS_OWNED(*record->Flag7(id)))
                        isNew = true;
                    break;
                case 8:
                    if (!SAVE_IS_OWNED(*record->Flag8(id)))
                        isNew = true;
                    break;
                case 9:
                    if (!SAVE_IS_OWNED(*record->Flag9(id)))
                        isNew = true;
                    break;
                case 10:
                    if (!SAVE_IS_OWNED(*record->Flag10(id)))
                        isNew = true;
                    break;
                case 11:
                    if (!SAVE_IS_OWNED(*record->Flag11(id)))
                        isNew = true;
                    break;
                case 16:
                    if (!FUN_001cdb3c(record, id))
                        isNew = true;
                    break;
                }
                if (isNew) {
                    FUN_002092cc(self, kind, id, 0);
                    self->gotPrize = 1;
                }
            }
        }
        if (self->hasCourse) {
            int course = DAT_003eaaf0.course;
            if (!SAVE_IS_OWNED(*record->Flag5(course))) {
                FUN_002092cc(self, 5, course, 0);
                self->gotPrize = 1;
            }
        }
        if (self->hasExtras) {
            int id1 = DAT_003eaaf0.extraId1;
            int id2 = DAT_003eaaf0.extraId2;
            int id3a = DAT_003eaaf0.extraId3a;
            int id3b = DAT_003eaaf0.extraId3b;
            if (id1 >= 0) {
                FUN_002092cc(self, 1, id1, 0);
                self->gotPrize = 1;
            }
            if (id2 >= 0) {
                FUN_002092cc(self, 2, id2, 0);
                self->gotPrize = 1;
            }
            if (id3a > 0) {
                FUN_002092cc(self, 3, id3a, 0);
                self->gotPrize = 1;
            }
            if (id3b > 0) {
                FUN_002092cc(self, 3, id3b, 0);
                self->gotPrize = 1;
            }
        }
    }
}
