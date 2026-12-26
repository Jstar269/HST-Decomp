/* HSTMATCH module=EBOOT.BIN start=0x0005ada4 end=0x0005aea4 symbol=FUN_0005ada4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct RecycleObject0005ada4 {
    const void *vtable;
    unsigned char unknown_04[76];
    void *owner;
    unsigned char unknown_54[16];
    void *entries[2];
};

struct RecycleList0005ada4 {
    void **entries;
    unsigned size;
    unsigned capacity;
};

struct False {};

extern "C" {
extern const char DAT_0030701c[];
extern const char DAT_0030703c[];
extern RecycleList0005ada4 DAT_00331364;
void FUN_0005afb4(RecycleList0005ada4 *list, void *const *entry, False);
}

static inline void ReturnEntry(RecycleList0005ada4 &list, void *const &entry)
{
    if (list.size < list.capacity) {
        ++list.size;
        list.entries[list.size - 1] = entry;
    } else {
        FUN_0005afb4(&list, &entry, False());
    }
}

static inline void DestroyEntries(RecycleObject0005ada4 *object)
{
    if (object != 0) {
        object->vtable = DAT_0030703c;
        if (object->owner != 0) {
            unsigned index = 0;

            do {
                if (object->entries[index] != 0) {
                    ReturnEntry(DAT_00331364, object->entries[index]);
                    object->entries[index] = 0;
                }
                ++index;

            } while (index < 2);
        }
    }
}

extern "C" RecycleObject0005ada4 *FUN_0005ada4(RecycleObject0005ada4 *object, short mode)
{
    if (object != 0) {
        object->vtable = DAT_0030701c;
        DestroyEntries(object);
        if (mode > 0) {
            ::operator delete(object);
        }
    }
    return object;
}

