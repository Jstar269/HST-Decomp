/* HSTMATCH module=hstp_trans_main.prx start=0x0005d768 end=0x0005d7e8 symbol=FUN_0005d768 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): copied both four-component vectors into a checked row; corrected by an AI agent (Claude Code, claude-opus-5-6): set each vector of the row in an inline function that checks the index; exact match verified; names and types await human review. */
#include "hst/vec.h"

typedef struct {
  Float4 first;
  Float4 second;
} FloatRow;

typedef struct {
  char pad00[0x18];
  int count;
  FloatRow *rows;
} FloatBuffer;

/* Sets the first vector of row `index`, if the buffer has that row. */
static inline void SetFirst(FloatBuffer *self, int index, const Float4 *v)
{
  if (index < self->count) {
    FloatRow *row = &self->rows[index];
    row->first.x = v->x;
    row->first.y = v->y;
    row->first.z = v->z;
    row->first.w = v->w;
  }
}

/* Sets the second vector of row `index`, if the buffer has that row. */
static inline void SetSecond(FloatBuffer *self, int index, const Float4 *v)
{
  if (index < self->count) {
    FloatRow *row = &self->rows[index];
    row->second.x = v->x;
    row->second.y = v->y;
    row->second.z = v->z;
    row->second.w = v->w;
  }
}

void FUN_0005d768(FloatBuffer *self, int index, const Float4 *a, const Float4 *b)
{
  SetFirst(self, index, a);
  SetSecond(self, index, b);
}
