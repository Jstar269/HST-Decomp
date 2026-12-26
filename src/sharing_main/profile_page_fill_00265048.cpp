/* HSTMATCH module=hstp_trans_main.prx start=0x00265048 end=0x002652c8 symbol=FUN_00265048 lang=c++ helpers=FUN_0026396c@0x0026396c-0x00263998 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. The local logger is placed by helpers=. */
enum { PLAYERS = 4, FIRST_CUSTOM = 15, LEVEL_STEP = 10 };

struct Profile {
    short chara;            /* 0x00 */
    short stat[5];          /* 0x02, the last one is the level */
    char pad0c[0x20 - 0x0c];
    unsigned short portrait; /* 0x20 */
    char pad22[0x64 - 0x22];
    unsigned char color;    /* 0x64 */
    char pad65[2];
    unsigned char racket;   /* 0x67 */
    char name[0x82 - 0x68]; /* 0x68 */
    unsigned char hand;     /* 0x82 */
    char pad83[0xa0 - 0x83];
    signed char rank;       /* 0xa0 */
    char pada1[0xee - 0xa1];
    unsigned char saved;    /* 0xee */
    char padef[0x120 - 0xef];
};
struct ProfileTable {
    char pad[24];
    Profile profile[PLAYERS];
};
struct Entry {
    char pad[0x14];
    signed char type;       /* 0x14 */
    char pad15[556 - 0x15];
};
struct EntryGroup {
    Entry *entries;
    unsigned size;
    char pad[16];
};
struct Stats {
    char data[200];
};
struct ProfilePage {
    char pad00[8];
    int portrait[PLAYERS];  /* 0x008 */
    char name[PLAYERS][17]; /* 0x018 */
    unsigned char custom[PLAYERS]; /* 0x05c */
    char pad60[0xfc - 0x60];
    int color[PLAYERS];     /* 0x0fc */
    int power[PLAYERS];     /* 0x10c */
    int control[PLAYERS];   /* 0x11c */
    int speed[PLAYERS];     /* 0x12c */
    int spin[PLAYERS];      /* 0x13c */
    int volley[PLAYERS];    /* 0x14c */
    int progress[PLAYERS];  /* 0x15c */
    int type[PLAYERS];      /* 0x16c */
    int level[PLAYERS];     /* 0x17c */
    int rank[PLAYERS];      /* 0x18c */
};
extern "C" {
extern const char DAT_002d0154[];
extern const char DAT_002d012c[];
extern const char DAT_002d011c[];
extern EntryGroup *DAT_003ea848;
extern ProfileTable DAT_003eaaf0;
extern const char DAT_003a5ae8[]; /* "%d\n" */
static void FUN_0026396c(...) {}
char *FUN_000149a8(char *to, const char *from);
void FUN_000dba70(Stats *stats);
void FUN_000dbb20(Stats *stats, int flag);
int FUN_00170e50(Entry *entry, Stats *stats);
int FUN_00170ef0(Entry *entry, Stats *stats);
int FUN_00171014(Entry *entry, Stats *stats);
int FUN_001710b4(Entry *entry, Stats *stats);
int FUN_00171154(Entry *entry, Stats *stats);
int FUN_001711f4(EntryGroup *group, const char *name);
void FUN_00212e50(Stats *stats, int chara, int a, int b, int c, int d, int level, int racket, int rank);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_0026396c(DAT_002d0154, txt, DAT_002d011c, line); for (;;) {} } } while (0)

static inline Entry *GetEntry(EntryGroup *group, int index)
{
    HST_ASSERT(0 <= index && (unsigned)index < group->size, DAT_002d012c, 236);
    return &group->entries[index];
}

extern "C" void FUN_00265048(ProfilePage *self, int player)
{
    Profile *profile = &DAT_003eaaf0.profile[player];
    if (profile->chara >= FIRST_CUSTOM)
        self->custom[player] = 1;
    else
        self->custom[player] = 0;
    if (self->custom[player] != 0)
        self->portrait[player] = profile->portrait;
    else
        self->portrait[player] = profile->chara;
    FUN_000149a8(self->name[player], profile->name);
    int index = FUN_001711f4(&DAT_003ea848[self->custom[player]], self->name[player]);
    Entry *entry = GetEntry(&DAT_003ea848[self->custom[player]], index);
    FUN_0026396c(DAT_003a5ae8, player);
    FUN_0026396c(DAT_003a5ae8, profile->rank);
    FUN_0026396c(DAT_003a5ae8, profile->hand);
    Stats stats;
    FUN_000dba70(&stats);
    FUN_00212e50(&stats, profile->chara, profile->stat[0], profile->stat[1], profile->stat[2], profile->stat[3],
                 profile->stat[4], profile->racket, profile->rank);
    self->color[player] = profile->saved != 0 ? profile->color : 0;
    self->power[player] = FUN_00170e50(entry, &stats);
    self->control[player] = FUN_00170ef0(entry, &stats);
    self->speed[player] = FUN_00171014(entry, &stats);
    self->spin[player] = FUN_00171154(entry, &stats);
    self->volley[player] = FUN_001710b4(entry, &stats);
    self->type[player] = entry->type;
    self->progress[player] = profile->stat[4] % LEVEL_STEP;
    self->level[player] = profile->stat[4];
    self->rank[player] = profile->saved != 0 ? profile->rank + 1 : 0;
    FUN_000dbb20(&stats, -1);
}
