/* HSTMATCH module=hstp_trans_main.prx start=0x000bdf54 end=0x000be1f4 symbol=FUN_000bdf54 lang=c++ helpers=FUN_000bd6f0@0x000bd6f0-0x000bd71c */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" {
static void FUN_000bd6f0(...) {}
}
extern "C" const char DAT_0037b7e4[], DAT_0037b810[], DAT_0037b818[], DAT_0037b98c[], DAT_0037b9b8[], DAT_0037b9e0[], DAT_0037ba14[];
struct Name_000bdf54 { char c[6]; };
struct Self_000bdf54 {
    char pad_00[0xc];
    unsigned short port;
    char pad_0e[0x10 - 0xe];
    unsigned short unk_10;
    char pad_12[0x28 - 0x12];
    int state;
    char pad_2c[0x38 - 0x2c];
    Name_000bdf54 name;
    Name_000bdf54 peer;
    char pad_44[0x16c - 0x44];
    int socket;
    char pad_170[0x174 - 0x170];
    int extra;
    unsigned char host;
    char pad_179[3];
    int unk_17c;
    char pad_180[0x18c - 0x180];
    int buffer;
    int unk_190;
    char pad_194[0x198 - 0x194];
    int unk_198;
};
struct Game_000bdf54 { char pad_00[0x38]; int unk_38; };
extern "C" Game_000bdf54 *DAT_003e1e04;
extern "C" unsigned char FUN_000c0fbc(Game_000bdf54 *, int *, unsigned short, int, int);
extern "C" void FUN_000bf50c();
extern "C" void FUN_000bf550();
extern "C" int FUN_002c7b70(int, int, int, int, int, int, int, int, void (*)());
extern "C" int FUN_002c7b58(int, int, int, int, int, int, int);
extern "C" void FUN_000becfc(Self_000bdf54 *, Name_000bdf54 *, int, int, int);
extern "C" int FUN_000bf018(Self_000bdf54 *, Name_000bdf54 *);
static inline void SetState_000bdf54(Self_000bdf54 *self, int state)
{
    self->state = state;
    switch (self->state) {
    case 4:
    case 8:
        self->unk_17c = FUN_000c0fbc(DAT_003e1e04, &DAT_003e1e04->unk_38, self->unk_10, 1444, 0);
        break;
    case 10:
        FUN_000bd6f0(DAT_0037b7e4, DAT_0037b810, DAT_0037b818, 313);
        for (;;) {}
    }
}
extern "C" int FUN_000bdf54(Self_000bdf54 *self, bool host, int buffer, int extra, int param)
{
    self->host = host;
    self->buffer = buffer;
    int mode = host ? 1 : 2;
    int r = FUN_002c7b70(mode, buffer, self->port, 0x800, 5000000, 10000000, 3, 500000, host ? FUN_000bf50c : FUN_000bf550);
    if (r < 0) {
        FUN_000bd6f0(DAT_0037b98c, r);
        return 0;
    }
    self->socket = r;
    FUN_000bd6f0(DAT_0037b9b8);
    self->extra = extra;
    if (mode != 1) {
        extra = 0;
        param = 0;
    }
    r = FUN_002c7b58(self->socket, 17, 0x2000, 17, 0, extra, param);
    if (r < 0) {
        FUN_000bd6f0(DAT_0037b9e0, r);
        return 0;
    }
    if (host) {
        self->peer = self->name;
        FUN_000becfc(self, &self->peer, 0, 0, -1);
        self->unk_190 = 1;
        self->unk_198 = FUN_000bf018(self, &self->name);
        SetState_000bdf54(self, 4);
    } else {
        SetState_000bdf54(self, 5);
    }
    FUN_000bd6f0(DAT_0037ba14);
    return 1;
}
