/* HSTMATCH module=hstp_trans_main.prx start=0x002915fc end=0x002918a8 symbol=FUN_002915fc lang=c++ */
/* Reconstruction by an AI agent: port of pair_pick_00280188.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct False_2915fc {};
struct Tag_2915fc {};

struct Vec_2915fc {  /* growable int array */
    int *data;         /* 0x00 */
    unsigned size;     /* 0x04 */
    unsigned capacity; /* 0x08 */
};

extern "C" {
extern const char DAT_003a772c[], DAT_003a7734[], DAT_003a7760[], DAT_003a7774[], DAT_003a7788[];
extern void FUN_00297b90(struct Vec_2915fc *vec, int n);
extern int FUN_00065fa4(int obj);
extern int FUN_00066038(int obj, int idx, int sub);
extern int FUN_000661a8(int obj, int idx, int sub);
extern void FUN_002918a8(const char *fmt, ...);
extern void FUN_00055108(struct Vec_2915fc *vec, int *val, Tag_2915fc flag);
extern void FUN_0005514c(struct Vec_2915fc *vec, int flag);
extern unsigned FUN_0001342c(void);
extern unsigned char FUN_0000d644(int v);
}

extern "C" int FUN_002915fc(int *table, unsigned char *out, int key, int sub, False_2915fc)
{
    struct Vec_2915fc listA;
    struct Vec_2915fc listB;
    int i, count;
    int valA, valB, result;
    unsigned matches, pick;

    listA.data = 0;
    listA.size = 0;
    listA.capacity = 0;
    listB.data = 0;
    listB.size = 0;
    listB.capacity = 0;
    if (listA.capacity < 0x20)
        FUN_00297b90(&listA, 0x20);
    if (listB.capacity < 0x20)
        FUN_00297b90(&listB, 0x20);

    i = 0;
    count = FUN_00065fa4(*table);
    while (i < count) {
        FUN_002918a8(DAT_003a772c, FUN_00066038(*table, i, 0),
                     FUN_000661a8(*table, i, sub + 2));
        if (key == FUN_00066038(*table, i, 0)) {
            valA = FUN_000661a8(*table, i, sub + 2);
            if (listA.size < listA.capacity) {
                listA.size = listA.size + 1;
                listA.data[listA.size - 1] = valA;
            } else {
                FUN_00055108(&listA, &valA, Tag_2915fc());
            }
            valB = FUN_000661a8(*table, i, 1);
            if (listB.size < listB.capacity) {
                listB.size = listB.size + 1;
                listB.data[listB.size - 1] = valB;
            } else {
                FUN_00055108(&listB, &valB, Tag_2915fc());
            }
        }
        i++;
        count = FUN_00065fa4(*table);
    }

    matches = listA.size;
    if (!(matches > 0)) {
        FUN_002918a8(DAT_003a7734, DAT_003a7760, DAT_003a7774, 118);
        for (;;) {}
    }
    if (!(listB.size > 0)) {
        FUN_002918a8(DAT_003a7734, DAT_003a7788, DAT_003a7774, 119);
        for (;;) {}
    }
    if (matches == 0 || listB.size == 0) {
        FUN_0005514c(&listB, 0);
        FUN_0005514c(&listA, 0);
        return 0;
    }
    {
        pick = FUN_0001342c() % matches;
        *out = FUN_0000d644(listB.data[pick] + 5);
        result = listA.data[pick];
        FUN_0005514c(&listB, 0);
        FUN_0005514c(&listA, 0);
        return result;
    }
}
