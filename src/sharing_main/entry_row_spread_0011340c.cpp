/* HSTMATCH module=hstp_trans_main.prx start=0x0011340c end=0x00113800 symbol=FUN_0011340c lang=c++ */
/* Clone of src/eboot/entry_row_spread_0010cf4c.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Fill a row with count copies of a picture part: the pictures are spread evenly, overlapping when the row is too
   narrow for them. */
struct DrawEntry {            /* 20 bytes, see FUN_00106f68.c */
    int frame;                /* 0x00 */
    int part;                 /* 0x04 */
    short x;                  /* 0x08 */
    short y;                  /* 0x0a */
    short colorA;             /* 0x0c */
    int colorB;               /* 0x10 */
};

struct Frame {
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual short Width(int part);
};

struct RowInfo {
    char pad00[0x08];
    int frame;                /* 0x08 */
    int part;                 /* 0x0c */
    short left;               /* 0x10 */
    short top;                /* 0x12 */
    short right;              /* 0x14 */
    short bottom;             /* 0x16 */
    short colorA;             /* 0x18 */
    int colorB;               /* 0x1c */
};

struct DrawList {
    char pad00[0x04];
    Frame **frames;           /* 0x04 */
    char pad08[0x60 - 0x08];
    float x;                  /* 0x60 */
    float y;                  /* 0x64 */
    char pad68[0xd0 - 0x68];
    int part;                 /* 0xd0 */
};

extern "C" void FUN_00106f68(DrawList *, DrawEntry *, unsigned int count);

extern "C" void FUN_0011340c(DrawList *self, const RowInfo *info, int count)
{
    DrawEntry entries[128];
    const short left = info->left;
    const short top = info->top;
    const short right = info->right;
    int frame = info->frame;
    int part = info->part;
    int colorB = info->colorB;
    short colorA = info->colorA;
    self->x = left;
    self->y = top;
    short space = right - left;
    int n = 0;
    short offset = 0;
    short step = self->frames[frame]->Width(part);
    space = space - step * count;
    if (space <= 0) {
        if (count > 1)
            step += (short)(space / (count - 1));
    } else {
        short gap = space / (short)count;
        offset += (short)(gap / 2);
        step += gap;
    }
    for (int i = 0; i < count; i++) {
        entries[n].frame = frame;
        entries[n].part = part;
        entries[n].x = offset + step * i;
        entries[n].y = 0;
        entries[n].colorA = colorA;
        entries[n].colorB = colorB;
        n++;
    }
    self->part = part;
    FUN_00106f68(self, entries, n);
}
