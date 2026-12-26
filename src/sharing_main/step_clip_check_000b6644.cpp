/* HSTMATCH module=hstp_trans_main.prx start=0x000b6644 end=0x000b667c symbol=FUN_000b6644 lang=c++ */
/* Reconstruction by an AI agent: port of step_clip_check_000b342c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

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
extern "C" int FUN_000b6644(Player *player)
{
    int clip = player->body->Clip();
    if (clip == 0x91 || clip == 0x93)
        return 1;
    return 0;
}
