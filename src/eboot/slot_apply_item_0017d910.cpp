/* HSTMATCH module=EBOOT.BIN start=0x0017d910 end=0x0017dab8 symbol=FUN_0017d910 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define SLOT_COUNT 4
#define ITEM_COUNT 15

inline void *operator new[](unsigned int, void *place)
{
    return place;
}

/* Animated part of a slot. */
struct SlotPart {
    virtual void v0();
    virtual void Update();
};

struct Accessory;

struct SlotEntry {
    char pad00[0x10];
    SlotPart part;          /* 0x10 */
    char pad14[0x68 - 0x14];
    Accessory *accessory;   /* 0x68 */
};

struct SlotList {
    SlotEntry **data;
    unsigned size;
    unsigned capacity;
    SlotEntry *&operator[](unsigned i) { return data[i]; }
};

struct SlotManager {
    char pad000[8];
    SlotList entries;       /* 0x008 */
    char pad014[0x2e4 - 0x14];
    int pending[1];         /* 0x2e4 */
};

struct ItemInfo {
    char pad00[9];
    unsigned char unk09;
    unsigned char unk0a;
};

struct ItemApi {
    char pad000[0x3ec];
    ItemInfo *(*info_of)(int item, int slot); /* 0x3ec */
};

struct Settings {
    char pad0000[0x1025];
    unsigned char item_state[ITEM_COUNT]; /* 0x1025 */
};

extern "C" {
Settings *FUN_0016bb88(void);
ItemApi *FUN_0016bc70(void);
int FUN_001fe984(void *pending, int slot, int tag);
void FUN_000931ec(SlotPart *part, int on, const unsigned char *flags, int special);
float FUN_0017dab8(SlotManager *self, int slot);
void FUN_00093484(SlotPart *part, float scale);
void FUN_000575fc(Accessory *accessory, int index, unsigned char special);
}

/* Passes the flag on to the slot's accessory. */
static inline void SetAccessoryFlag(SlotManager *self, int slot, unsigned char special)
{
    unsigned char flag = special;
    if (FUN_001fe984(self->pending, slot, 0) == 0) {
        Accessory *accessory = self->entries[slot]->accessory;
        if (accessory != 0) {
            for (int k = 0; k < 6; k++) {
                FUN_000575fc(accessory, k, flag);
            }
        }
    }
}

/* Applies the state of item `item` to every slot that has nothing pending. */
extern "C" void FUN_0017d910(SlotManager *self, int item)
{
    unsigned char special = 0;
    Settings *settings = FUN_0016bb88();
    int state;
    if (item >= 0 && item < ITEM_COUNT) {
        state = settings->item_state[item];
    } else {
        state = 1;
    }
    if (state == 2) {
        special = 1;
    }
    for (int i = 0; i < SLOT_COUNT; i++) {
        ItemInfo *info = FUN_0016bc70()->info_of(item, i);
        unsigned char second = info->unk0a != 0;
        unsigned char first = info->unk09 != 0;
        if (FUN_001fe984(self->pending, i, 0) == 0) {
            unsigned char flags[2];
            new (flags) unsigned char[2]();
            flags[0] = first;
            flags[1] = second;
            SlotEntry *entry = self->entries[i];
            FUN_000931ec(&entry->part, 1, flags, special);
            FUN_00093484(&entry->part, FUN_0017dab8(self, i));
            entry->part.Update();
        }
        SetAccessoryFlag(self, i, special);
    }
}
