/* HSTMATCH module=EBOOT.BIN start=0x000babb8 end=0x000bae04 symbol=FUN_000babb8 lang=c++ helpers=FUN_000ba3ac@0x000ba3ac-0x000ba3d8 */
/* Reconstruction by an AI agent from the disassembly (Claude Opus 5.6, lane lib); exact match verified; names and types await human review. */
extern "C" {
static void FUN_000ba3ac(...) {}
}
extern "C" const char DAT_002d5080[], DAT_002d50ac[], DAT_002d50d4[], DAT_002d5108[];
struct Name_000babb8 { char c[6]; };
struct Self_000babb8 {
    char pad_00[0xc];
    unsigned short port;
    char pad_0e[0x10 - 0xe];
    unsigned short unk_10;
    char pad_12[0x28 - 0x12];
    int state;
    char pad_2c[0x38 - 0x2c];
    Name_000babb8 name;
    Name_000babb8 peer;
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
struct Game_000babb8 { char pad_00[0x38]; int unk_38; };
extern "C" Game_000babb8 *DAT_00338ac4;
extern "C" unsigned char FUN_000bda40(Game_000babb8 *, int *, unsigned short, int, int);
extern "C" void FUN_000bc098();
extern "C" void FUN_000bc0dc();
extern "C" int FUN_002b7de8(int, int, int, int, int, int, int, int, void (*)());
extern "C" int FUN_002b7dd0(int, int, int, int, int, int, int);
extern "C" void FUN_000bb888(Self_000babb8 *, Name_000babb8 *, int, int, int);
extern "C" int FUN_000bbba4(Self_000babb8 *, Name_000babb8 *);
static inline void SetState_000babb8(Self_000babb8 *self, int state)
{
    self->state = state;
    switch (self->state) {
    case 4:
    case 8:
        self->unk_17c = FUN_000bda40(DAT_00338ac4, &DAT_00338ac4->unk_38, self->unk_10, 1444, 0);
        break;
    case 10:
        break;
    }
}
extern "C" int FUN_000babb8(Self_000babb8 *self, bool host, int buffer, int extra, int param)
{
    self->host = host;
    self->buffer = buffer;
    int mode = host ? 1 : 2;
    int r = FUN_002b7de8(mode, buffer, self->port, 0x800, 5000000, 10000000, 3, 500000, host ? FUN_000bc098 : FUN_000bc0dc);
    if (r < 0) {
        FUN_000ba3ac(DAT_002d5080, r);
        return 0;
    }
    self->socket = r;
    FUN_000ba3ac(DAT_002d50ac);
    self->extra = extra;
    if (mode != 1) {
        extra = 0;
        param = 0;
    }
    r = FUN_002b7dd0(self->socket, 17, 0x2000, 17, 0, extra, param);
    if (r < 0) {
        FUN_000ba3ac(DAT_002d50d4, r);
        return 0;
    }
    if (host) {
        self->peer = self->name;
        FUN_000bb888(self, &self->peer, 0, 0, -1);
        self->unk_190 = 1;
        self->unk_198 = FUN_000bbba4(self, &self->name);
        SetState_000babb8(self, 4);
    } else {
        SetState_000babb8(self, 5);
    }
    FUN_000ba3ac(DAT_002d5108);
    return 1;
}
