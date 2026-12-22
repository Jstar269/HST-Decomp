/* HSTMATCH module=EBOOT.BIN start=0x001ba9b4 end=0x001baac0 symbol=FUN_001ba9b4 lang=c99 */
/* Typed reconstruction from the prior draft; NEAR 10/67, names and types await review. */
typedef struct Entry {
    unsigned char active;
    char rest[47];
} Entry;
typedef struct Player {
    int unk00;
    int value;
} Player;
typedef struct Owner {
    int unk00;
    Player **players;
    char pad08[8];
    unsigned char active[4];
    unsigned char pending[4];
} Owner;
typedef struct Info {
    char pad00[64];
    short values[6];
    char pad4c[0xa6 - 0x4c];
    unsigned char mode;
    char pada7[0xdc - 0xa7];
    unsigned char flags[3];
} Info;
extern Info *FUN_001feec4(void);
extern int FUN_001baf80(int);
extern void FUN_002060f8(Player *, int, void *, unsigned char, unsigned char, unsigned char, unsigned char);

void FUN_001ba9b4(Owner *self, int idx, Entry **arr)
{
    Entry *e = *arr + idx;
    Info *info;
    int r;
    int first, b0, b1, b2, is2;
    Player *player;

    if (!e->active) return;
    info = FUN_001feec4();
    first = info->values[0];
    {
        int buf[6] = {0};
        buf[0] = first;
        buf[1] = info->values[1];
        buf[2] = info->values[2];
        buf[3] = info->values[3];
        buf[4] = info->values[4];
        buf[5] = info->values[5];
        r = (unsigned char)FUN_001baf80(self->players[idx]->value);
        player = self->players[idx];
        is2 = info->mode == 2;
        b0 = info->flags[2];
        b1 = info->flags[0];
        b2 = info->flags[1];
        FUN_002060f8(player, r, buf, b0, b1, b2, is2);
        self->active[idx] = 1;
        self->pending[idx] = 0;
    }
}
// NEAR 10: the final stores now match; the argument-load sequence at +0xb0 remains out of order.
// Caller argument types int, char and unsigned char and narrowing the helper's int result all retain 10.
// Earlier draft ruled out ordering the el/mode/flag source statements and declaration permutations.
// improved by lane terraflex-20261205 (unreviewed): 14 -> 10 differing words
