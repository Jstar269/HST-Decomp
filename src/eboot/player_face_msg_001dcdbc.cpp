/* HSTMATCH module=EBOOT.BIN start=0x001dcdbc end=0x001dd0a4 symbol=FUN_001dcdbc lang=c++ */
/* Reconstruction by an AI agent: port of player_face_msg_001eaf5c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 { float x, y, z, w; };
struct Matrix { float m[16]; } __attribute__((aligned(16)));
struct Snapshot { Vec4 a, b, c; float t0, t1; int i0, i1, id; Matrix mat; };
struct Match { char pad[0x521]; unsigned char wet; };
struct Status { char pad0[0x140]; Snapshot snap; };
struct Game { char pad0[0x88]; Status *status; char pad1[0xa0 - 0x8c]; Match *match; };
struct Rally { char pad[0x5d]; unsigned char busy; };
extern "C" {
void FUN_0004c644(Vec4 *dst, const Vec4 *src);
void FUN_0004c5cc(Matrix *dst, const Matrix *src);
int FUN_000df000(Rally *r);
extern Game *DAT_003386b0;
extern Rally *DAT_00338b44;
}
struct Player {
    char pad0[0x40]; int id; char pad1[0xc0 - 0x44]; int state; unsigned char dirty; char pad2[3]; int timer; unsigned char pad3; unsigned char skip;
    void SetState(int s) { if (state != s) { state = s; dirty = 1; } }
    void Face()
    {
        if (state != 6) {
            if (!FUN_000df000(DAT_00338b44) && !DAT_00338b44->busy) {
                timer = 0;
                SetState(4);
            }
        }
    }
};
extern "C" int FUN_001dcdbc(Player *p, int msg)
{
    switch (msg) {
    case 0:
    case 1:
        break;
    case 22:
    case 14:
        p->SetState(1);
        break;
    case 8:
        p->timer = 0;
        p->SetState(1);
        break;
    case 9:
    case 10:
    case 11:
        break;
    case 20: {
        Snapshot *src = &DAT_003386b0->status->snap;
        Snapshot s;
        FUN_0004c644(&s.a, &src->a);
        FUN_0004c644(&s.b, &src->b);
        FUN_0004c644(&s.c, &src->c);
        s.t0 = src->t0;
        s.t1 = src->t1;
        s.i0 = src->i0;
        s.i1 = src->i1;
        s.id = src->id;
        FUN_0004c5cc(&s.mat, &src->mat);
        if (s.id == p->id) {
            p->timer = 0;
            p->SetState(6);
        } else {
            p->Face();
        }
        break;
    }
    case 12:
        p->Face();
        break;
    case 21:
        p->skip = 1;
        break;
    case 18:
        if (DAT_003386b0->match->wet)
            p->SetState(7);
        else
            p->SetState(2);
        break;
    case 16:
        p->timer = 0;
        p->SetState(2);
        break;
    case 17:
        p->timer = 0;
        p->SetState(1);
        break;
    }
    return 0;
}
