/* HSTMATCH module=hstp_trans_main.prx start=0x00101828 end=0x0010187c symbol=FUN_00101828 lang=c99 */
/* Clone of src/eboot/bind_slots_000fc0ec.c (hstclone.py tag s10200333g2r1s) corrected by an AI agent (Codex, gpt-6.3-astra): bound the new screen item to the two list fields; exact match verified; names and types await human review. */
typedef struct {
    char pad00[0x7c];
    int unk7c;
    int unk80;
} ItemList;

typedef struct {
    char pad00[0x14];
    int *unk14;
    int *unk18;
} ScreenItem;

extern ScreenItem *FUN_00107364(ItemList *, int, int, int, int, int, int, int, unsigned, int, void *, const char *);

void FUN_00101828(ItemList *self, int texture, int frame, int x0, int y0, int x1, int y1, int z,
                  unsigned color, int unk10, void *child, const char *options)
{
    ScreenItem *item = FUN_00107364(self, texture, frame, x0, y0, x1, y1, z, color, unk10, child, options);
    item->unk14 = &self->unk80;
    item->unk18 = &self->unk7c;
}
