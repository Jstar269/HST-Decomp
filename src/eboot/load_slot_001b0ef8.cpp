/* HSTMATCH module=EBOOT.BIN start=0x001b0ef8 end=0x001b10b0 symbol=FUN_001b0ef8 lang=c++ data=0x002e96fc */
/* Reconstruction by an AI agent: port of load_slot_001be964.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
extern "C" int DAT_002e5148[5];
extern "C" char *DAT_002c5a34[];
extern "C" void *FUN_00000bcc(unsigned);
extern "C" void *FUN_000623f8(void *);
extern "C" void FUN_00014788(char *, const char *);
extern "C" bool FUN_001b1744(int);
extern "C" void FUN_001b177c(char *);
extern "C" void FUN_00062468(void *, const char *, bool);
struct Self_001be964 {
    void *slot[474];
    char pad_768[0x79c - 0x768];
    int primary;
    int fallback;
};
static inline bool Has_001be964(Self_001be964 *self, int i) { return i < 474 && self->slot[i] != 0; }
static inline bool Pick_001be964(Self_001be964 *self, int kind)
{
    if (kind == 1)
        return true;
    if (kind == 2)
        return false;
    int id = self->primary;
    if (id < 0)
        id = self->fallback;
    return FUN_001b1744(id);
}
extern "C" void FUN_001b0ef8(Self_001be964 *self, int index, int kind, bool flag, const char *name)
{
    if (Has_001be964(self, index))
        return;
    void *m = FUN_00000bcc(20);
    if (m != 0)
        m = FUN_000623f8(m);
    self->slot[index] = m;
    bool wide = flag;
    if (!flag) {
        for (unsigned i = 0; i < 5; i++) {
            if (index == DAT_002e5148[i]) {
                wide = true;
                break;
            }
        }
    }
    char path[256] = "data/sound/";
    if (name)
        FUN_00014788(path, name);
    else
        FUN_00014788(path, DAT_002c5a34[index]);
    if ((index >= 195 && index <= 473) || index == 42) {
        if (Pick_001be964(self, kind))
            FUN_001b177c(path);
    }
    FUN_00062468(self->slot[index], path, wide);
}
