/* HSTMATCH module=hstp_trans_main.prx start=0x000efb04 end=0x000f126c symbol=FUN_000efb04 lang=c++ */
/* Reconstruction by an AI agent: port of swing_quads_draw_000ea8f4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Draws the two quads between the sixth last and the last record of the ring: one stretched forward from the recorded
   line, one stretched back. */
#pragma inline_depth(8)
#pragma exceptions off

#define HST_SHARING_MAIN
#include "hst/quad_buffer.h"

#define RECORDS 40
#define DRAWN_RECORDS 6
#define LAST_FRAME 14
#define QUAD_VERTICES 4
#define DROP 0.3f

/* One record: the points of this frame and of the one before. */
struct Record {
    Vec4 tip, grip;             /* 0x00 */
    Vec4 unk20, unk30;
    Vec4 last_tip, last_unk50, last_grip;   /* 0x40 */
};

struct RecordRing {
    char pad00[0x3c];
    Texture *texture;           /* 0x3c */
    Primitive *forward;         /* 0x40 */
    Primitive *backward;        /* 0x44 */
    char pad48[8];
    Record records[RECORDS];    /* 0x50 */
    int count;                  /* 0x11d0 */
};

static inline void Fill(Primitive *&primitive, const Vec4 &p0, const Vec4 &p1, const Vec4 &p2, const Vec4 &p3)
{
    Color c;
    c.x = 128.0f;
    c.y = 128.0f;
    c.z = 128.0f;
    c.w = 64.0f;
    PrimitiveNext(primitive);
    primitive->SetPosition(0, p0);
    primitive->SetPosition(1, p1);
    primitive->SetPosition(2, p2);
    primitive->SetPosition(3, p3);
    primitive->SetColor(0, c);
    primitive->SetColor(1, c);
    primitive->SetColor(2, c);
    primitive->SetColor(3, c);
    primitive->SetTexture(0, 0.0f, 0.0f, 1.0f);
    primitive->SetTexture(1, 1.0f, 0.0f, 1.0f);
    primitive->SetTexture(2, 0.0f, 1.0f, 1.0f);
    primitive->SetTexture(3, 1.0f, 1.0f, 1.0f);
    PrimitiveSetUsed(primitive, QUAD_VERTICES);
}

extern "C" void FUN_000efb04(RecordRing *self)
{
    if (self->count < DRAWN_RECORDS)
        return;
    int first = self->count - DRAWN_RECORDS;

    Vec4 p0 = self->records[first].tip + 1.0f * (self->records[first].tip - self->records[first].last_tip);
    Vec4 p1 = self->records[self->count - 1].tip +
              1.0f * (self->records[self->count - 1].tip - self->records[self->count - 1].last_tip);
    p0.y -= DROP;
    p1.y -= DROP;
    Vec4 p2 = self->records[first].grip;
    p2.z = p2.z + 1.0 * (p2.z - self->records[first].last_grip.z);
    Vec4 p3 = self->records[self->count - 1].grip;
    p3.z = p3.z + 1.0 * (p3.z - self->records[self->count - 1].last_grip.z);
    Fill(self->forward, p0, p1, p2, p3);
    if (self->count < LAST_FRAME)
        DrawPrimitive(self->forward, self->texture, &IDENTITY);

    p0 = self->records[first].tip - 1.5f * (self->records[first].tip - self->records[first].last_tip);
    p1 = self->records[self->count - 1].tip -
         1.5f * (self->records[self->count - 1].tip - self->records[self->count - 1].last_tip);
    p0.y -= DROP;
    p1.y -= DROP;
    p2 = self->records[first].grip;
    p2.z = p2.z - 1.5 * (p2.z - self->records[first].last_grip.z);
    p3 = self->records[self->count - 1].grip;
    p3.z = p3.z - 1.5 * (p3.z - self->records[self->count - 1].last_grip.z);
    Fill(self->backward, p0, p1, p2, p3);
    if (self->count < LAST_FRAME)
        DrawPrimitive(self->backward, self->texture, &IDENTITY);
}
