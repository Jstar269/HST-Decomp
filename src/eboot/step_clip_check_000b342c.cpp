/* HSTMATCH module=EBOOT.BIN start=0x000b342c end=0x000b3464 symbol=FUN_000b342c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */

struct Animation {
    char pad000[0x124];
    int clip;                   /* 0x124 */
};

struct Body {
    char pad00[0x58];
    Animation *animation;       /* 0x58 */
    int Clip() const { return animation ? animation->clip : -1; }
};

struct Player {
    char pad000[0x5bc];
    Body *body;                 /* 0x5bc */
};

/* Whether the player's body plays clip 0x91 or 0x93. The step sounds at 0x001b76ec ask for it. */
extern "C" int FUN_000b342c(Player *player)
{
    int clip = player->body->Clip();
    if (clip == 0x91 || clip == 0x93)
        return 1;
    return 0;
}
