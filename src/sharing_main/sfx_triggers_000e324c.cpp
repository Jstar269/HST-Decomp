/* HSTMATCH module=hstp_trans_main.prx start=0x000e324c end=0x000e3630 symbol=FUN_000e324c lang=c++ */
/* Clone of src/eboot/sfx_triggers_000df060.cpp (hstclone.py tag c21sn6s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the shared Ball vector and sample position when dispatching trigger IDs; exact match verified; names and types await human review. */
#include "hst/ball.h"

struct Player {
    char pad0[0x144];
    unsigned side;
    char pad1[0x440 - 0x148];
    int unk440;
    char pad2[0x494 - 0x444];
    float unk494;
    char pad3[0x4cc - 0x498];
    unsigned char unk4cc;
    unsigned char unk4cd;
};
struct Rec {
    char pad[0x10];
    BallVec4 pos;
};
/* Game singleton: the player table, the ball and the receiver of the trigger ids. */
struct Game {
    char pad0[0x70];
    Player *players[6];
    Ball *ball;
    char pad1[0xa8 - 0x8c];
    void *sfx;
};
/* Event object: flags and ids that select which trigger ids are sent. */
struct Self {
    char pad0[0x61];
    unsigned char unk61;
    unsigned char unk62;
    char pad1[0x67 - 0x63];
    unsigned char unk67;
    char pad2[0x6c - 0x68];
    int kind;
    char pad3[0x71 - 0x70];
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    char pad4[0x7c - 0x75];
    int unk7c;
    char pad5[0x84 - 0x80];
    unsigned char unk84;
    unsigned char unk85;
    char pad6[0x90 - 0x86];
    int unk90;
    unsigned unk94;
    int player_index;
    unsigned side;
};
extern Game *DAT_003e19f0;
extern "C" {
Player *FUN_00089f84(Game *);
int FUN_00089fd8(Game *, int);
void FUN_001c32b8(void *, int);
int FUN_000ab60c(Player *, BallVec4 *);
}

/* Sends the trigger ids (190..207) that match the event flags, the player's side and the ball state. */
extern "C" void FUN_000e324c(Self *self)
{
    Player *pl = FUN_00089f84(DAT_003e19f0);
    if (self->side == pl->side) {
        if (FUN_00089fd8(DAT_003e19f0, self->player_index) != 0) {
            if (self->unk71 != 0) {
                FUN_001c32b8(DAT_003e19f0->sfx, 199);
            }
        } else {
            if (self->unk72 != 0) {
                FUN_001c32b8(DAT_003e19f0->sfx, 200);
            }
        }
        return;
    }
    if (FUN_00089fd8(DAT_003e19f0, self->player_index) != 0) {
        Ball *ball = DAT_003e19f0->ball;
        BallVec *path = &ball->vecA;
        int off = 0;
        if (path->size == 0) {
            off = path->size - 1;
        }
        const Rec *samples = (const Rec *)path->data;
        const Rec *rec = &samples[off];
        BallVec4 v;
        v.x = rec->pos.x;
        v.y = rec->pos.y;
        v.z = rec->pos.z;
        v.w = rec->pos.w;
        if (self->unk85 != 0) {
            FUN_001c32b8(DAT_003e19f0->sfx, 202);
        }
        bool b;
        if (self->unk61 != 0 && self->player_index >= 0 && self->side != DAT_003e19f0->players[self->player_index]->side) {
            b = true;
        } else {
            b = false;
        }
        if (b) {
            switch (self->kind) {
            case 8:
            case 9:
            case 10:
                FUN_001c32b8(DAT_003e19f0->sfx, 193);
                break;
            default:
                if (FUN_000ab60c(pl, &v) != 0) {
                    FUN_001c32b8(DAT_003e19f0->sfx, 192);
                }
            }
        } else {
            if (self->unk84 != 0) {
                switch (self->kind) {
                case 11:
                    FUN_001c32b8(DAT_003e19f0->sfx, 194);
                    break;
                case 12:
                    FUN_001c32b8(DAT_003e19f0->sfx, 195);
                    if (self->unk7c > 0) {
                        FUN_001c32b8(DAT_003e19f0->sfx, 190);
                    } else if (self->unk7c < 0) {
                        FUN_001c32b8(DAT_003e19f0->sfx, 191);
                    }
                    break;
                }
            }
        }
        if (self->unk67 != 0) {
            FUN_001c32b8(DAT_003e19f0->sfx, 196);
        }
    } else {
        if (self->unk94 == (pl->side ^ 1)) {
            if (self->unk90 >= 3) {
                if (pl->unk494 == 0.0f) {
                    FUN_001c32b8(DAT_003e19f0->sfx, 203);
                }
            }
            if (pl->unk4cc != 0) {
                if (pl->unk4cd == 0) {
                    FUN_001c32b8(DAT_003e19f0->sfx, 197);
                }
            }
            if (pl->unk4cd != 0) {
                FUN_001c32b8(DAT_003e19f0->sfx, 198);
            }
            if (self->unk73 != 0) {
                FUN_001c32b8(DAT_003e19f0->sfx, 205);
            }
            if (self->unk74 != 0) {
                FUN_001c32b8(DAT_003e19f0->sfx, 206);
            }
        }
    }
    if (pl->unk440 >= 2) {
        FUN_001c32b8(DAT_003e19f0->sfx, 204);
    }
    if (self->unk62 != 0) {
        FUN_001c32b8(DAT_003e19f0->sfx, 207);
    }
}
