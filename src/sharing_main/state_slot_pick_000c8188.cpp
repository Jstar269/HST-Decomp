/* HSTMATCH module=hstp_trans_main.prx start=0x000c8188 end=0x000c82dc symbol=FUN_000c8188 lang=c++ */
/* Reconstruction by an AI agent: port of state_slot_pick_000c48ec.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_0037c478[], DAT_0037c4f8[], DAT_0037c4b8[];
extern "C" void FUN_000c7fa4(const char *, ...);
struct Slot {
    unsigned char mode;
    char pad[0xdf];
    unsigned char busy;
    char pad2[0x120 - 0xe1];
};
extern "C" Slot DAT_003eaaf0[];
extern "C" int DAT_0037c4c8[];

static inline bool Free(int idx)
{
    return DAT_003eaaf0[idx].busy == 0;
}

extern "C" void FUN_000c8188(void)
{
    int n = DAT_003eaaf0[0].mode == 0 ? 2 : 4;
    int i = 0;
    unsigned char mode = DAT_003eaaf0[0].mode;
    int *dst;
    if (n > 0) {
        dst = DAT_0037c4c8;
        do {
            *dst = -1;
            if (Free(i)) {
                *dst = i;
            } else {
                int a;
                if (mode == 1) {
                    a = (i + 2) % 4;
                    if (Free(a)) {
                        *dst = a;
                        continue;
                    }
                }
                if ((i & 1) == 0)
                    a = i + 1;
                else
                    a = i - 1;
                if (Free(a)) {
                    *dst = a;
                } else {
                    int b = (a + 2) % 4;
                    if (Free(b)) {
                        *dst = b;
                    } else {
                        FUN_000c7fa4(DAT_0037c478, DAT_0037c4f8, DAT_0037c4b8, 163);
                        for (;;) {}
                    }
                }
            }
        } while (++dst, ++i < n);
    }
}
