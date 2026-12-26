/* HSTMATCH module=EBOOT.BIN start=0x00285f3c end=0x002861e0 symbol=FUN_00285f3c lang=c++ */
/* Reconstruction by an AI agent: port of net_error_update_0029754c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern DialogMgr *DAT_003415ac;
extern AdhocNet *DAT_00338ac4;
extern int DAT_00338ac8;
extern void *DAT_0034a138;
extern Scene *DAT_003386b0;
extern char DAT_002c0e20;
extern char DAT_002c0e1c;
extern char DAT_002c0e18;
int FUN_001155c0(DialogMgr *);
void FUN_00103628(DialogMgr *, int);
void FUN_00116414(MsgVec *, int, Tag);
int FUN_001eca14(void *);
void FUN_00280404(void);
TextNode *FUN_0018c9f4(int);
void FUN_00114168(DialogMgr *, int, char *, int, int);
}

#define HST_ASSERT(cond, txt, line) ((void)0)

static inline char *GetText(int bank, int idx)
{
    TextNode *n = FUN_0018c9f4(bank);
    if (n->unk4 == 0)
        return &DAT_002c0e20;
    if (n->limits->unk8 < bank)
        return &DAT_002c0e1c;
    if (n->texts->count <= idx)
        return &DAT_002c0e18;
    return n->texts->table[idx];
}

extern "C" int FUN_00285f3c(ErrDialog *self)
{
    if (FUN_001155c0(DAT_003415ac) != 0) {
        if (DAT_003415ac->unk68 == 6) {
            FUN_00103628(DAT_003415ac, 1);
            FUN_00116414(&DAT_003415ac->vec8c, DAT_003415ac->vec8c.size, Tag());
            if (DAT_00338ac4->unk178 == 0 ||
                ((DAT_0034a138 == 0 || FUN_001eca14(DAT_0034a138) == 0) &&
                 (DAT_003386b0 == 0 || DAT_003386b0->unk5b == 0))) {
                if (!self->done) {
                    FUN_00280404();
                }
            }
            return 0;
        }
    }
    if (!self->done) {
        DialogMgr *mgr = DAT_003415ac;
        ModeList *list = mgr->list54;
        HST_ASSERT(list->item_count > 0, "sprite_index >= 0 && sprite_index < GetSpriteNum()", 1019);
        if (((list->items[0]->flags & MODE_ITEM_LOCKED) != 0 || mgr->unk68 != 6) && DAT_00338ac8 != 0) {
            switch (DAT_00338ac8) {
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
                FUN_00114168(DAT_003415ac, 6, self->text, 0, 0);
            }
        }
    }
    return 1;
}
