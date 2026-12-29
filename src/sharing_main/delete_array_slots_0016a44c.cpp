/* HSTMATCH module=hstp_trans_main.prx start=0x0016a44c end=0x0016a4b4 symbol=FUN_0016a44c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loop over the three slots; exact match verified; names and types await human review. */
struct SlotObject { virtual ~SlotObject(); };

enum { SLOT_COUNT = 3 };

struct SlotOwner {
    char pad00[0x34];
    SlotObject *slot[SLOT_COUNT];   /* 0x34 */
};

extern "C" SlotOwner *DAT_003e9738;

/* Deletes the three slot objects of the global owner. */
extern "C" void FUN_0016a44c(void)
{
    SlotOwner *owner = DAT_003e9738;
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (owner->slot[i] != 0) {
            delete owner->slot[i];
            owner->slot[i] = 0;
        }
    }
}
