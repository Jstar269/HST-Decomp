/* HSTMATCH module=EBOOT.BIN start=0x0012441c end=0x00124610 symbol=FUN_0012441c lang=c++ */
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
extern Game *DAT_003386b0;
extern Env *DAT_00340284;
extern unsigned int DAT_00310fc8;
extern int DAT_002da1dc;
extern int DAT_002da1e0;
extern "C" {
int FUN_000b3490(int);
int FUN_0012520c(Self *, int);
int FUN_00125514(Self *, int, int, int);
float FUN_00130b10(Env *);
void FUN_001258bc(Self *, int);
}

extern "C" void FUN_0012441c(Self *self)
{
    if (self->active == 0) {
        return;
    }
    Cell *cell = DAT_003386b0->f88;
    int s1 = cell->f23c;
    int s0 = cell->f234;
    int code = 0;
    if (FUN_000b3490(DAT_003386b0->f70) != 0) {
        code = 12;
    } else if (DAT_00340284->f8c != 2 && s0 == 0 && s1 == 2) {
        code = 13;
    } else if (DAT_003386b0->f9c->f58 == DAT_002da1dc + FUN_0012520c(self, 7)) {
        code = 14;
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
        } else {
            DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
            int r = (int)((DAT_00310fc8 >> 16) & 0x7fff) % 100;
            if (r < DAT_002da1e0) {
                int idx = FUN_00125514(self, code, 0, 0);
                if (idx >= 0) {
                    float d = FUN_00130b10(DAT_00340284);
                    self->f90 = (int)((float)self->f90 + (self->f84 - d));
                    FUN_001258bc(self, idx);
                }
            }
            self->timer = 60.0f;
        }
    }
}
// NEAR (hstmatch 122/125 words; 3 words short, all in branch delay slots). Everything is instruction-for-instruction the
// retail sequence except three delay slots that retail leaves unfilled with a nop (ours fills them):
//  1. after the hold-check call: retail `beqz v0,ELSE; nop` and ELSE starts with its own `lui v1,0x34`; ours `beqzl v0,ELSE+4; lui v1,0x34`.
//  2. second timer test: retail `bc1t ELSE; nop` (ELSE keeps its `lui v1,0x31`); ours `bc1tl ELSE+4; lui v1,0x31`.
//  3. end of the `timer == 1.0f` arm: retail `swc1; b END; nop`; ours `b END; swc1` (store in the delay slot).
// Found: `self->timer += 1.0f` (not `t + 1.0f`) gives retail's `add.s f0,f1,f0` operand order. Also differs: retail loads f84 into
// $f2 before f90 into $f1 (sub first, then cvt) in `f90 = (int)((float)f90 + (f84 - d))`; ours loads f90 first; source order
// (diff local, swapped operands, += form) does not change the schedule.
// Ruled out for the delay slots (~20 compiles): if/else-if chain, `13` case first, nested else, ternary code selection
// (`code = c ? 12 : ...` collapses the branches), `hold` local, bool/unsigned char return type of 0x b3490, `#pragma peephole off`,
// swapped timer if/else (`t <= 0` first). Digest section 5: ternary selects give `beqz; nop` where `if` gives a likely
// branch, so the retail source probably uses a conditional-expression form for the code selection and the timer arms.
// near miss from lane hst-camera-near (unreviewed)
