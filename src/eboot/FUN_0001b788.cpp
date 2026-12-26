/* HSTMATCH module=EBOOT.BIN start=0x0001b788 end=0x0001b880 symbol=FUN_0001b788 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag g2) corrected by an AI agent: masked rotate-left-3 hash, real wrap-around scan. */
extern "C" int FUN_00014934(char *name, void *record);

struct Entry
{
    unsigned int id;
    void **data;
};

struct Table
{
    Entry *entries;
    unsigned int count;
};

extern "C" void *FUN_0001b788(Table *table, char *name)
{
    Entry *e;
    char *p = name;
    unsigned int h = 0;
    unsigned int rot;
    unsigned int home;
    unsigned int i;

    for (; *p != 0; p++) {
        rot = ((h << 3) & 0xfffffff8u) | ((h >> 29) & 7u);
        h = rot ^ (*p << 7);
    }
    i = h % table->count;
    home = i;
    for (;;) {
        while ((int)i < (int)table->count) {
            e = &table->entries[i];
        if (e->id == home) {
            if (FUN_00014934(name, *e->data) == 0)
                return e->data;
        } else if (e->id == 0xffffffff) {
            return 0;
        }
        i++;
        }
            i = 0;
    }
}
