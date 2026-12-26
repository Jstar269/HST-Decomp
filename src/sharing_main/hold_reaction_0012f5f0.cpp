/* HSTMATCH module=hstp_trans_main.prx start=0x0012f5f0 end=0x0012f7e4 symbol=FUN_0012f5f0 lang=c++ */
/* Clone of src/eboot/hold_reaction_0012441c.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane hst-camera-near); exact match verified; names and types await human review. */
/* Per-frame check whether the character reacts while a point is held: picks a reaction code, then starts it by
   chance and waits HOLD_FRAMES frames before the next try. */
#define HOLD_FRAMES 60.0f
enum { REACTION_NONE = 0, REACTION_RANGE = 12, REACTION_IDLE = 13, REACTION_MATCH = 14 };

struct Cell {
    char pad[0x234];
    int f234;
    int f238;
    int f23c;
};
struct Obj58 {
    char pad[0x58];
    int f58;
};
struct Game {
    char pad[0x70];
    int f70;
    char pad1[0x88 - 0x74];
    Cell *f88;
    char pad2[0x9c - 0x8c];
    Obj58 *f9c;
};
struct Env {
    char pad[0x8c];
    int f8c;
};
struct Self {
    char pad[0x74];
    float timer;
    char pad1[0x79 - 0x78];
    unsigned char active;
    char pad2[0x84 - 0x7a];
    float f84;
    char pad3[0x90 - 0x88];
    int f90;
};
extern Game *DAT_003e19f0;
extern Env *DAT_003e95c4;
extern unsigned int DAT_003ba2c8;
extern int DAT_003811bc;
extern int DAT_003811c0;
extern "C" {
int FUN_000b66a8(int);
int FUN_001303e0(Self *, int);
int FUN_001306e8(Self *, int, int, int);
float FUN_0013c0c8(Env *);
void FUN_00130af0(Self *, int);
}

extern "C" void FUN_0012f5f0(Self *self)
{
    if (self->active == 0) {
        return;
    }
    Cell *cell = DAT_003e19f0->f88;
    int phase = cell->f23c;
    int busy = cell->f234;
    int code = REACTION_NONE;
    if (FUN_000b66a8(DAT_003e19f0->f70) != 0) {
        code = REACTION_RANGE;
    } else if (DAT_003e95c4->f8c != 2 && busy == 0 && phase == 2) {
        code = REACTION_IDLE;
    } else if (DAT_003e19f0->f9c->f58 == DAT_003811bc + FUN_001303e0(self, 7)) {
        code = REACTION_MATCH;
    }
    if (self->timer > 0.0f) {
        self->timer = self->timer - 1.0f;
    }
    if (code > 0) {
        float t = self->timer;
        if (t > 0.0f) {
            if (t == 1.0f) {
                self->timer += 1.0f;
            }
            return;
        } else {
            DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
            int roll = (int)((DAT_003ba2c8 >> 16) & 0x7fff) % 100;
            if (roll < DAT_003811c0) {
                int idx = FUN_001306e8(self, code, 0, 0);
                if (idx >= 0) {
                    self->f90 += self->f84 - FUN_0013c0c8(DAT_003e95c4);
                    FUN_00130af0(self, idx);
                }
            }
            self->timer = HOLD_FRAMES;
        }
    }
}
