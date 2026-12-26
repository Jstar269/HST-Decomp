/* HSTMATCH module=hstp_trans_main.prx start=0x00239cb8 end=0x00239ea4 symbol=FUN_00239cb8 lang=c++ */
/* Clone of src/eboot/replay_block_ctor_0022a744.cpp (hstclone.py tag r25b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* Constructor of the 0x1250-byte replay block that ctor_state_block_0022a4b8.cpp embeds: builds the 48 entries,
   clears the block and gives every entry its empty value. The block type has no owning header yet. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
};
struct Entry {
    int actor;
    int target;
    short from;
    short to;
    short frame;
    char empty;
    char flags;
    Vec4 position, rotation;
    Entry();
};

struct ReplayBlock {
    Entry entries[48];
    char pad[0x10]; // 2304 to 2320
    int t0;         // 2320
    int t1;         // 2324
    int t2;         // 2328
    int t3;         // 2332
    int t4;         // 2336
    int t5;         // 2340
    int t6;         // 2344
    int t7;         // 2348
    int t8;         // 2352
    int t9;         // 2356
    int t10;        // 2360
    char b0;        // 2364
    char b1;        // 2365
    char b2;        // 2366
    char b3;        // 2367
    char b4;        // 2368
    int arr3[256];
    int arr4[256];
    int arr5[64];
} __attribute__((aligned(16)));

extern "C" {
    extern Vec4 DAT_002cc290;
    extern Vec4 DAT_002cc280;

    void FUN_000114c0(void *dst, int val, unsigned int size);
}
inline Entry::Entry()
    : actor(-1), target(-1), from(-1), to(-1), frame(0), empty(1), flags(0),
      position(DAT_002cc290), rotation(DAT_002cc280)
{
}

extern "C" ReplayBlock *FUN_00239cb8(ReplayBlock *self) {
    Entry *cur = self->entries;
    do {
        cur->actor = -1;
        cur->target = -1;
        cur->from = -1;
        cur->to = -1;
        cur->frame = 0;
        cur->empty = 1;
        cur->flags = 0;
        cur->position = DAT_002cc290;
        cur->rotation = DAT_002cc280;
        cur++;
    } while (cur < self->entries + 48);

    FUN_000114c0(self, 0, 0x1250);

    for (unsigned int i = 0; i < 48; i++) {
        self->entries[i] = Entry();
    }

    self->t0 = -1;
    self->t1 = -1;
    self->t2 = 0;
    self->t3 = -1;
    self->t4 = -1;
    self->t5 = 0;
    self->t6 = -1;
    self->t7 = 0;
    self->t8 = -1;
    self->t9 = 0;
    self->t10 = 0;
    self->b0 = 0;
    self->b1 = 0;
    self->b2 = 0;
    self->b3 = 0;
    self->b4 = 0;

    return self;
}
