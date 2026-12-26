/* HSTMATCH module=EBOOT.BIN start=0x000a7874 end=0x000a7aa0 symbol=FUN_000a7874 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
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

struct Ctx {
    char pad[0x268];
    int first;            /* 0x268 */
    EntryList list;       /* 0x26c */
};

struct Obj {
    char pad[0x5a8];
    float unk5a8;
};

struct Limits {
    char pad[0x3c];
    float unk3c;
};

extern "C" {
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
Limits *FUN_000b3c68(Obj *obj);
int FUN_000a8080(Obj *obj, const Vec4 *pos, int id);
}

/* Finds the active entry nearest to `pos` on the ground, from the first index of the context on. */
extern "C" bool FUN_000a7874(Obj *obj, Entry *out, const Ctx *ctx, Vec4 pos, int check, int idOffset)
{
    bool found = false;
    float best = 3.4028235e+38f;
    int i;
    const EntryList &list = ctx->list;
    for (i = ctx->first; i < list.Size(); ++i) {
        Entry e;
        e = list[i];
        if (e.active != 0 && e.pos.z * obj->unk5a8 < -2.0f
            && e.pos.y >= -(0.95f * FUN_000b3c68(obj)->unk3c * 0.01f)) {
            Vec4 d;
            FUN_00022434(&d, &pos, &e.pos);
            float dist = d.x * d.x + d.z * d.z;
            if (best > dist) {
                if (check == 0 || FUN_000a8080(obj, &e.pos, e.id + idOffset) >= 0) {
                    best = dist;
                    found = true;
                    *out = e;
                }
            }
        }
    }
    return found;
}
