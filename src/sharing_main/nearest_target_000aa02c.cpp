/* HSTMATCH module=hstp_trans_main.prx start=0x000aa02c end=0x000aa268 symbol=FUN_000aa02c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern const char DAT_0037a6cc[];
extern const char DAT_0037ac9c[];
extern const char DAT_0037a704[];
void FUN_00097e3c(const char *, ...);
float fabsf(float);
void FUN_00022478(Vec4 *out, const Vec4 *a, const Vec4 *b);
Limits *FUN_000b6e80(Obj *obj);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, txt, DAT_0037a704, line); for (;;) {} } } while (0)

extern "C" bool FUN_000aa02c(Obj *obj, Entry *out, const EntryList &list, Vec4 pos, int skip, int inFront, int low)
{
    int i;
    bool found = false;
    float best = 3.4028235e+38f;
    HST_ASSERT(&list != 0, DAT_0037ac9c, 8609);
    for (i = 0; i < list.Size() - skip; ++i) {
        Entry e;
        e = list[i];
        Vec4 p;
        FUN_00022478(&p, &e.pos, &obj->side);
        float z;
        float y;
        y = p.y;
        z = p.z;
        if (low == 0 || y >= -(0.95f * FUN_000b6e80(obj)->unk3c * 0.01f)) {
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
