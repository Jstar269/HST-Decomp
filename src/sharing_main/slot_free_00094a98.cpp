/* HSTMATCH module=hstp_trans_main.prx start=0x00094a98 end=0x00094ba4 symbol=FUN_00094a98 lang=c++ */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): typed owner, plain loop; exact match verified; names and types await human review. */
#pragma opt_unroll_loops off
extern "C" {
extern void FUN_00094494(...), FUN_0005e634(...), FUN_00093ef0(...);
extern const char DAT_00378b80[], DAT_00378bac[], DAT_00378bd0[];
}
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00094494(DAT_00378b80, DAT_00378bac, DAT_00378bd0, line); for (;;) {} } } while (0)

struct Part { virtual ~Part(); };
struct Extra;

struct SlotOwner {
    int ids[9];             /* 0x00 -1 is none; 1 to 7 belong to slot 2, 8 to slot 5 */
    char unk24[0x50 - 0x24];
    Part *slots[6];         /* 0x50 */
    char unk68[8];
    Extra *extra;           /* 0x70 belongs to slot 0 */
};

static inline void Free(Part *&part)
{
    if (part) {
        delete part;
        part = 0;
    }
}

/* Frees the part in a slot. */
extern "C" void FUN_00094a98(SlotOwner *owner, int n)
{
    HST_ASSERT(n >= 0 && n < 6, 715);
    if (owner->slots[n]) {
        Free(owner->slots[n]);
        if (n == 0 && owner->extra) {
            FUN_0005e634(owner->extra, 1);
            owner->extra = 0;
        }
        if (n == 2) {
            for (unsigned i = 0; i < 7; i++)
                owner->ids[i + 1] = -1;
        }
        if (n == 5)
            owner->ids[8] = -1;
        FUN_00093ef0(owner);
    }
}
