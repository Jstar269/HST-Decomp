/* HSTMATCH module=EBOOT.BIN start=0x00091090 end=0x0009117c symbol=FUN_00091090 lang=c++ */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6), corrected by an AI agent (Claude Code, claude-opus-5-6): append() is the member of the shared vector template in hst/append_vector.h, which the other element types use too; this function is its overload with the empty tag; exact match verified; names and types await human review. */
/* Appends count copies of a record to a vector. */
#include "hst/append_vector.h"

struct Vec4 {
    float x, y, z, w;
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Record {
    int unk00;
    unsigned char unk04;
    int unk08;
    Vec4 unk10;
};

extern "C" {
unsigned FUN_0009156c(AppendVector<Record> *self, unsigned missing);
void FUN_000912e8(AppendVector<Record> *self, unsigned count, const Record &value);
}
inline void GrowVector(AppendVector<Record> *self, unsigned missing) { FUN_0009156c(self, missing); }
inline void AppendSlow(AppendVector<Record> *self, unsigned count, const Record &value) { FUN_000912e8(self, count, value); }

extern "C" void FUN_00091090(AppendVector<Record> *self, unsigned count, const Record &value, CountTag)
{
    self->append(count, value);
}
