/* HSTMATCH module=EBOOT.BIN start=0x0015dec0 end=0x0015df28 symbol=FUN_0015dec0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): plain loop over the three slots; exact match verified; names and types await human review. */
struct SlotObject { virtual ~SlotObject(); };

enum { SLOT_COUNT = 3 };

struct SlotOwner {
    char pad00[0x34];
    SlotObject *slot[SLOT_COUNT];   /* 0x34 */
};

extern "C" SlotOwner *DAT_003403f8;

/* Deletes the three slot objects of the global owner. */
extern "C" void FUN_0015dec0(void)
{
    SlotOwner *owner = DAT_003403f8;
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (owner->slot[i] != 0) {
            delete owner->slot[i];
            owner->slot[i] = 0;
        }
    }
}
