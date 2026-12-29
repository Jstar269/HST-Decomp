/* HSTMATCH module=hstp_trans_main.prx start=0x000dda88 end=0x000ddc0c symbol=FUN_000dda88 lang=c++ helpers=FUN_001469e0@0x001469e0-0x00146eb4,FUN_000dd96c@0x000dd96c-0x000dd998 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. In the original file 0x000dd1e8 (etc_offset_load), which multiplies doubles, does that: with it in front the code is the same. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Looks up a model and part name in the two EtcOffset maps; if the entry is not unset (0x7fff), writes the scaled x/y/z offset (times 0.1f) to out, logs it, and returns true. */
#include "hst/ground_dim.h"

#define OFFSET_UNSET 0x7fff

struct Vec3 {
    float x, y, z;
};

struct EtcOffset {
    short v[3];
    EtcOffset() { v[0] = OFFSET_UNSET; v[1] = OFFSET_UNSET; v[2] = OFFSET_UNSET; }
    EtcOffset(const EtcOffset &o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }
    bool operator==(const EtcOffset &o) const { return v[0] == o.v[0] && v[1] == o.v[1] && v[2] == o.v[2]; }
    bool IsValid() const { return !(*this == EtcOffset()); }
};

struct OffsetList {
    EtcOffset *data;
    unsigned size;
    unsigned capacity;
};

struct RowNode {
    RowNode *left;
    RowNode *right;
    int pad;
    short id;
    OffsetList offsets;
};

struct RowIter {
    RowNode *node;
    RowIter() {}
    RowIter(RowNode *n) : node(n) {}
};

struct NameNode {
    NameNode *left;
    NameNode *right;
    int pad;
    int name[3];
    short column;
};

struct NameIter {
    NameNode *node;
    NameIter() {}
    NameIter(NameNode *n) : node(n) {}
};

struct RowMap;
struct NameMap;

extern "C" {
void FUN_001469e0(DimGround *self) { DimStep(self); }
static void FUN_000dd96c(...) {}
RowIter FUN_000ddd44(RowMap *, const short *);
NameIter FUN_000ddc0c(NameMap *, const void *);
extern const char DAT_0037d6f8[];
}

struct RowMap {
    int pad;
    RowNode header;
    RowIter find(const short &k) { RowIter r = FUN_000ddd44(this, &k); return r; }
    RowIter end() { return RowIter(&header); }
};

struct NameMap {
    int pad;
    NameNode header;
    NameIter find(const void *k) { NameIter r = FUN_000ddc0c(this, k); return r; }
    NameIter end() { return NameIter(&header); }
};

extern "C" {
extern NameMap DAT_003e1e58;
extern RowMap DAT_003e1e74;

bool FUN_000dda88(Vec3 *out, short id, const void *name)
{
    RowNode *row = DAT_003e1e74.find(id).node;
    if (row != DAT_003e1e74.end().node) {
        NameNode *col = DAT_003e1e58.find(name).node;
        if (col != DAT_003e1e58.end().node) {
            EtcOffset off = row->offsets.data[col->column];
            if (off.IsValid()) {
                out->x = 0.1f * (float)off.v[0];
                out->y = 0.1f * (float)off.v[1];
                out->z = 0.1f * (float)off.v[2];
                FUN_000dd96c(DAT_0037d6f8, out->x, out->y, out->z);
                return true;
            }
        }
    }
    return false;
}
}
