/* HSTMATCH module=hstp_trans_main.prx start=0x0029754c end=0x00297820 symbol=FUN_0029754c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
#include "hst/mode_list.h"
#include "hst/adhoc_net.h"
#include "hst/scene.h"

struct Tag {};

struct MsgVec {
    void *data;
    int size;
};

struct DialogMgr {
    char pad00[0x54];
    ModeList *list54;
    char pad58[0x68 - 0x58];
    int unk68;
    char pad6c[0x8c - 0x6c];
    MsgVec vec8c;
};

struct Limits {
    char pad0[8];
    int unk8;
};

struct Texts {
    char pad0[0xc0];
    char **table;
    int count;
};

struct TextNode {
    char pad0[4];
    int unk4;
    Limits *limits;
    Texts *texts;
};

struct ErrDialog {
    char *text;
    unsigned char done;
};

extern "C" {
extern DialogMgr *DAT_003ea8ec;
extern AdhocNet *DAT_003e1e04;
extern int DAT_003e1e08;
extern void *DAT_003f3470;
extern Scene *DAT_003e19f0;
extern char DAT_002d10d4;
extern char DAT_002d10d0;
extern char DAT_002d10cc;
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
int FUN_001204dc(DialogMgr *);
void FUN_00108f54(DialogMgr *, int);
void FUN_00121330(MsgVec *, int, Tag);
int FUN_001fad84(void *);
void FUN_002918d4(void);
void FUN_002918a8(const char *, ...);
TextNode *FUN_001991d4(int);
void FUN_0011e940(DialogMgr *, int, char *, int, int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_002918a8(DAT_002d0090, txt, DAT_002d0050, line); for (;;) {} } } while (0)

static inline char *GetText(int bank, int idx)
{
    TextNode *n = FUN_001991d4(bank);
    if (n->unk4 == 0)
        return &DAT_002d10d4;
    if (n->limits->unk8 < bank)
        return &DAT_002d10d0;
    if (n->texts->count <= idx)
        return &DAT_002d10cc;
    return n->texts->table[idx];
}

extern "C" int FUN_0029754c(ErrDialog *self)
{
    if (FUN_001204dc(DAT_003ea8ec) != 0) {
        if (DAT_003ea8ec->unk68 == 6) {
            FUN_00108f54(DAT_003ea8ec, 1);
            FUN_00121330(&DAT_003ea8ec->vec8c, DAT_003ea8ec->vec8c.size, Tag());
            if (DAT_003e1e04->unk178 == 0 ||
                ((DAT_003f3470 == 0 || FUN_001fad84(DAT_003f3470) == 0) &&
                 (DAT_003e19f0 == 0 || DAT_003e19f0->unk5b == 0))) {
                if (!self->done) {
                    FUN_002918d4();
                }
            }
            return 0;
        }
    }
    if (!self->done) {
        DialogMgr *mgr = DAT_003ea8ec;
        ModeList *list = mgr->list54;
        HST_ASSERT(list->item_count > 0, DAT_002d005c, 1019);
        if (((list->items[0]->flags & MODE_ITEM_LOCKED) != 0 || mgr->unk68 != 6) && DAT_003e1e08 != 0) {
            switch (DAT_003e1e08) {
            case (int)0x80410b03:
                self->text = GetText(17, 3);
                break;
            case (int)0x80410b0f:
                self->text = GetText(17, 4);
                break;
            default:
                self->text = GetText(17, 16);
                break;
            }
            if (self->text != 0) {
                FUN_0011e940(DAT_003ea8ec, 6, self->text, 0, 0);
            }
        }
    }
    return 1;
}
