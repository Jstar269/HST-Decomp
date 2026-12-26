/* HSTMATCH module=EBOOT.BIN start=0x0001b6c4 end=0x0001b73c symbol=FUN_0001b6c4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
struct HashEntry_0001b6c4 {
    int key;
    void *val;
};
struct HashTable_0001b6c4 {
    struct HashEntry_0001b6c4 *entries;
    int cap;
};
struct Item_0001b6c4 {
    int key;
};
extern int FUN_0001b73c(struct HashTable_0001b6c4 *t, int key);

void FUN_0001b6c4(struct HashTable_0001b6c4 *self, struct Item_0001b6c4 *item)
{
    int h = FUN_0001b73c(self, item->key);
    int idx = h;
    for (;;) {
        while (idx < self->cap) {
            struct HashEntry_0001b6c4 *e = &self->entries[idx];
            if (e->key == -1) {
                e->key = h;
                e->val = item;
                return;
            }
            idx++;
        }
        idx = 0;
    }
}
