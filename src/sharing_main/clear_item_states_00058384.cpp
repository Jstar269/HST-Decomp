/* HSTMATCH module=hstp_trans_main.prx start=0x00058384 end=0x0005848c symbol=FUN_00058384 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): a loop over the function 0x00057648, which the compiler inlined here; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the item is tested for null twice, in front of SAFE_DELETE and in it. */

enum { TRACK_COUNT = 2, NO_ITEM = -1 };

/* An item with its buffer; the destructor is 0x00056de8. */
struct OwnedBuffer {
    void *buffer;
    void *unk04;
    bool owned;
    ~OwnedBuffer();
};

struct ItemVector {
    OwnedBuffer **data;
    unsigned count;
    unsigned capacity;
    unsigned size() const { return count; }
    OwnedBuffer *&operator[](unsigned i) { return data[i]; }
};

/* What a track plays: the number of an item, and of a second one. */
struct Track {
    int item;               /* 0x00 */
    char pad04[0x20 - 4];
    int item2;              /* 0x20 */
    char pad24[0x34 - 0x24];
};

struct Anim {
    char pad00[0xe0];
    ItemVector items;       /* 0xe0 */
    char padec[4];
    Track tracks[TRACK_COUNT];  /* 0xf0 */
};

extern "C" {
void FUN_000587ac(float, Anim *, int track, int item);
void FUN_00058814(float, Anim *, int track, int item, float, float);
}

/* Deletes an object and forgets it. */
#define SAFE_DELETE(p) if ((p) != 0) { delete (p); (p) = 0; }

/* Takes an item away from the tracks that use it and deletes it. The same function stands alone at 0x00057648. */
inline void ReleaseItem(Anim *self, int index)
{
    if (index < 0)
        return;
    if (index >= self->items.size())
        return;
    for (unsigned i = 0; i < TRACK_COUNT; i++) {
        if (self->tracks[i].item == index)
            FUN_000587ac(0.0f, self, i, NO_ITEM);
        if (self->tracks[i].item2 == index)
            FUN_00058814(0.0f, self, i, NO_ITEM, 0.0f, 0.0f);
    }
    if (self->items[index] != 0) {
        SAFE_DELETE(self->items[index]);
    }
}

/* Releases all items. */
extern "C" void FUN_00058384(Anim *self)
{
    for (unsigned i = 0; i < self->items.size(); i++)
        ReleaseItem(self, i);
}
