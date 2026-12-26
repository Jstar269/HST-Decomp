/* HSTMATCH module=EBOOT.BIN start=0x000a7664 end=0x000a7874 symbol=FUN_000a7664 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; names and types await human review. */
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

struct Obj {
    char pad[0x5a0];
    Vec4 side;
};

struct Limits {
    char pad[0x3c];
    float unk3c;
};

extern "C" {
float fabsf(float);
void FUN_00022450(Vec4 *out, const Vec4 *a, const Vec4 *b);
Limits *FUN_000b3c68(Obj *obj);
}

/* Finds the entry nearest in depth to `pos`, leaving out the last `skip` entries. */
extern "C" bool FUN_000a7664(Obj *obj, Entry *out, const EntryList &list, Vec4 pos, int skip, int inFront, int low)
{
    int i;
    bool found = false;
    float best = 3.4028235e+38f;
    for (i = 0; i < list.Size() - skip; ++i) {
        Entry e;
        e = list[i];
        Vec4 p;
        FUN_00022450(&p, &e.pos, &obj->side);
        float z;
        float y;
        y = p.y;
        z = p.z;
        if (low == 0 || y >= -(0.95f * FUN_000b3c68(obj)->unk3c * 0.01f)) {
            if (inFront == 0 || z <= pos.z) {
                float dist = fabsf(z - pos.z);
                if (best > dist) {
                    best = dist;
                    found = true;
                    *out = e;
                }
            }
        }
    }
    return found;
}
