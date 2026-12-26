/* HSTMATCH module=EBOOT.BIN start=0x00254bd0 end=0x00254e18 symbol=FUN_00254bd0 lang=c++ helpers=FUN_00254378@0x00254378-0x002543a4 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Fills one player's column of the profile page from the saved profile: portrait, name, the five rated values, level. */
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
    char pad[20];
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
extern EntryGroup *DAT_00341508;
extern ProfileTable DAT_003417b8;
extern const char DAT_002fcf40[]; /* "%d\n" */
static void FUN_00254378(...) {}
char *FUN_000149a8(char *to, const char *from);
void FUN_000d7d80(Stats *stats);
void FUN_000d7e30(Stats *stats, int flag);
int FUN_00164c60(Entry *entry, Stats *stats);
int FUN_00164d00(Entry *entry, Stats *stats);
int FUN_00164e24(Entry *entry, Stats *stats);
int FUN_00164ec4(Entry *entry, Stats *stats);
int FUN_00164f64(Entry *entry, Stats *stats);
int FUN_00165004(EntryGroup *group, const char *name);
void FUN_002045e8(Stats *stats, int chara, int a, int b, int c, int d, int level, int racket, int rank);
}

extern "C" void FUN_00254bd0(ProfilePage *self, int player)
{
    Profile *profile = &DAT_003417b8.profile[player];
    if (profile->chara >= FIRST_CUSTOM)
        self->custom[player] = 1;
    else
        self->custom[player] = 0;
    if (self->custom[player] != 0)
        self->portrait[player] = profile->portrait;
    else
        self->portrait[player] = profile->chara;
    FUN_000149a8(self->name[player], profile->name);
    int index = FUN_00165004(&DAT_00341508[self->custom[player]], self->name[player]);
    Entry *entry = &DAT_00341508[self->custom[player]].entries[index];
    FUN_00254378(DAT_002fcf40, player);
    FUN_00254378(DAT_002fcf40, profile->rank);
    FUN_00254378(DAT_002fcf40, profile->hand);
    Stats stats;
    FUN_000d7d80(&stats);
    FUN_002045e8(&stats, profile->chara, profile->stat[0], profile->stat[1], profile->stat[2], profile->stat[3],
                 profile->stat[4], profile->racket, profile->rank);
    self->color[player] = profile->saved != 0 ? profile->color : 0;
    self->power[player] = FUN_00164c60(entry, &stats);
    self->control[player] = FUN_00164d00(entry, &stats);
    self->speed[player] = FUN_00164e24(entry, &stats);
    self->spin[player] = FUN_00164f64(entry, &stats);
    self->volley[player] = FUN_00164ec4(entry, &stats);
    self->type[player] = entry->type;
    self->progress[player] = profile->stat[4] % LEVEL_STEP;
    self->level[player] = profile->stat[4];
    self->rank[player] = profile->saved != 0 ? profile->rank + 1 : 0;
    FUN_000d7e30(&stats, -1);
}
