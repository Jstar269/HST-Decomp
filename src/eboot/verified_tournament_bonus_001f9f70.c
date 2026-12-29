/* HSTMATCH module=EBOOT.BIN start=0x001f9f70 end=0x001fa018 symbol=FUN_001f9f70 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the flags are an array of the 0x120-byte records, and the prototypes are real; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */

typedef struct Slot {
    unsigned char flag;       /* 0x00 */
    char pad01[0x120 - 0x01];
} Slot;

typedef struct Prize {
    char pad00[0x3cc];
    int player;               /* 0x3cc */
    char pad3d0[0x521 - 0x3d0];
    unsigned char unk521;     /* 0x521 */
} Prize;

struct Game;
struct Player;

extern int DAT_0034a678;
extern Slot DAT_003418bc[];
extern struct Game *DAT_003386b0;
extern unsigned char DAT_00341954;
extern struct Player *FUN_0008882c(struct Game *);
extern int FUN_001fb524(Prize *);
extern void FUN_0024e07c(void *, int);
extern void FUN_0024e0ec(void *, int);

/* In mode 49, and only while the player's flag is not set, passes the screen's two limits on to the slot grid. */
void FUN_001f9f70(Prize *self, void *grid)
{
    switch (DAT_0034a678) {
    case 49:
        if (DAT_003418bc[self->player].flag == 0) {
            FUN_0008882c(DAT_003386b0);
            FUN_0024e07c(grid, FUN_001fb524(self));
            if (self->unk521 != 0) {
                FUN_0024e0ec(grid, DAT_00341954);
            }
        }
        break;
    }
}
