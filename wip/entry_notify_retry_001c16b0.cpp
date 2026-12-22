/* HSTMATCH module=EBOOT.BIN start=0x001c16b0 end=0x001c184c symbol=FUN_001c16b0 lang=c++ */
struct Record {
    unsigned short words[4];
    unsigned char f8;
    unsigned char f9;
    unsigned char f10;
    unsigned char unk0b;
};
struct Request {
    unsigned char unk00;
    unsigned char current;
    short value;
    float progress;
    Record records[1];
};
struct Item {
    char unk00[0x68];
    char name[1];
};
struct GameTail {
    char unk00[0x130];
    unsigned char flag;
};
struct Game {
    char unk00[0x20];
    char name[0x10a5 - 0x20];
    unsigned char flags[15];
    char unk10b4[0x10d4 - 0x10b4];
    int value;
    char unk10d8[0x86a9c - 0x10d8];
    GameTail tail;
};
extern "C" {
extern Game *DAT_003415a8;
extern int DAT_0034a77c;
Item *FUN_00193474(int);
int FUN_0016bb98(int, const char *);
int FUN_0024dd40(float, int);
void FUN_001c1c50(int, const char *, int, unsigned short, unsigned short, unsigned short,
                  unsigned short, short, bool, bool, bool, int, int, int, int, void *,
                  int, int, unsigned char, int, unsigned char, int, int, unsigned char, void *);
}
extern "C" void FUN_001c16b0(int slot, int id, Request *request, int arg4, int arg5, unsigned char arg6)
{
    GameTail *tail = &DAT_003415a8->tail;
    short value = request->value;
    Record *record = &request->records[request->current];
    Item *item = FUN_00193474(id);
    Game *game = DAT_003415a8;
    unsigned char flag;
    if (id < 0)
        flag = 1;
    else if (id < 15)
        flag = game->flags[id];
    else
        flag = 1;
    int kind = FUN_0016bb98(id, item->name);
    int progress = FUN_0024dd40(request->progress, DAT_0034a77c);
    FUN_001c1c50(slot, game->name, id, record->words[0], record->words[1],
                 record->words[2], record->words[3], value, record->f9 != 0,
                 record->f10 != 0, record->f8 != 0, arg5, game->value, kind,
                 id, item->name, flag, tail->flag, 0, progress, 0, arg4, arg6, 0, item);
}
// NEAR 51/103: typed request records and the real 25-argument prototype
// improve the frame and call setup, but saved-register allocation, the
// split config-base access and flag bounds branches remain different.
// The value spill is short here while retail spills an int; changing it and
// the flag to int gives 53 differences. Config subobject/accessor,
// separate flags pointer, and declaration order did not improve the score.
// Game is a provisional duplicate of the existing setup data declaration.
// near miss from lane terraflex-20261205 (unreviewed)
