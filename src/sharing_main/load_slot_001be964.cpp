/* HSTMATCH module=hstp_trans_main.prx start=0x001be964 end=0x001beb1c symbol=FUN_001be964 lang=c++ data=0x00391184 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" int DAT_0038ca78[5];
extern "C" char *DAT_002d5f44[];
extern "C" void *FUN_00000bcc(unsigned);
extern "C" void *FUN_000632e4(void *);
extern "C" void FUN_00014788(char *, const char *);
extern "C" bool FUN_001bf768(int);
extern "C" void FUN_001bf7a0(char *);
extern "C" void FUN_00063354(void *, const char *, bool);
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
    return FUN_001bf768(id);
}
extern "C" void FUN_001be964(Self_001be964 *self, int index, int kind, bool flag, const char *name)
{
    if (Has_001be964(self, index))
        return;
    void *m = FUN_00000bcc(20);
    if (m != 0)
        m = FUN_000632e4(m);
    self->slot[index] = m;
    bool wide = flag;
    if (!flag) {
        for (unsigned i = 0; i < 5; i++) {
            if (index == DAT_0038ca78[i]) {
                wide = true;
                break;
            }
        }
    }
    char path[256] = "data/sound/";
    if (name)
        FUN_00014788(path, name);
    else
        FUN_00014788(path, DAT_002d5f44[index]);
    if ((index >= 195 && index <= 473) || index == 42) {
        if (Pick_001be964(self, kind))
            FUN_001bf7a0(path);
    }
    FUN_00063354(self->slot[index], path, wide);
}
