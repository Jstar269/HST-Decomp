/* HSTMATCH module=EBOOT.BIN start=0x000fc0ec end=0x000fc140 symbol=FUN_000fc0ec lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): bound the new screen item to the two list fields; exact match verified; names and types await human review. */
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

extern ScreenItem *FUN_0010192c(ItemList *, int, int, int, int, int, int, int, unsigned, int, void *, const char *);

void FUN_000fc0ec(ItemList *self, int texture, int frame, int x0, int y0, int x1, int y1, int z,
                  unsigned color, int unk10, void *child, const char *options)
{
    ScreenItem *item = FUN_0010192c(self, texture, frame, x0, y0, x1, y1, z, color, unk10, child, options);
    item->unk14 = &self->unk80;
    item->unk18 = &self->unk7c;
}
