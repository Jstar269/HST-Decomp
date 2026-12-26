/* HSTMATCH module=hstp_trans_main.prx start=0x000aa6e0 end=0x000aa8d4 symbol=FUN_000aa6e0 lang=c++ */
/* Clone of src/eboot/nearest_flagged_entry_000a7cec.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/prize_camera.h"
typedef PrizeVec4 Vec4;
struct Entry {
    int id;
    unsigned char active;
    int f8;
    Vec4 pos;
    Entry() {}
};

struct EntryList {
    Entry *data;
    unsigned int size;
    unsigned int cap;
    int Size() const { return size; }
    const Entry &operator[](unsigned int i) const
    {
        if (i >= size)
            i = size - 1;
        return data[i];
    }
};

struct Track {
    EntryList pending;
    EntryList done;
};

struct Holder {
    char pad[0x268];
    int first;
    Track track;
};

struct Obj {
    char pad[0x5a8];
    float side;
};

inline const int &max(const int &a, const int &b) { return a < b ? b : a; }

extern "C" int FUN_000aaa74(Obj *obj, Vec4 *pos, int id);


extern "C" int FUN_000aa6e0(Obj *obj, Entry *out, Holder *h, int, int idBase, float y)
{
    int i = h->first;
    float best = 3.4028235e+38f;
    int found = 0;
    Track &t = h->track;
    if (t.done.Size() > 0)
        i = max(i, t.done[0].id);
    for (; i < t.pending.Size(); ++i) {
        Entry e;
        e = t.pending[i];
        if (e.active && e.pos.z * obj->side < -2.0f) {
            float delta = e.pos.y - y;
            if (delta > 0.0f && best > delta && FUN_000aaa74(obj, &e.pos, e.id + idBase) >= 0) {
                found = 1;
                best = delta;
                *out = e;
            }
        }
    }
    return found;
}
