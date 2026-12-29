/* HSTMATCH module=hstp_trans_main.prx start=0x001d725c end=0x001d76b0 symbol=FUN_001d725c lang=c++ */
/* Reconstruction by an AI agent: port of talk_mark_update_001c8dc8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/talk_mark_update_001c8dc8.cpp. Tried only on src/eboot/lobby_near_target_update_001c92ac.cpp: references and values in one to seven layers at inline depths 3 to 8, which give other slots or fewer words. */
/* Shows the talk mark of the nearest person in front of the player who stands within 3, and hides it when there is
   none or while the lobby is busy. */
#pragma inline_depth(8)
#define TARGET_INIT_RANGE FUN_001dca30
#define TARGET_ERASE_RANGE FUN_001dbfb8
#define TARGET_LIST_DTOR FUN_001dce24
#define TARGET_ITER_COPY FUN_001d70c0
#define TARGET_ITER_NE FUN_001d70a8
#define TARGET_ITER_INC FUN_001d7094
#define TARGET_ITER_GET FUN_001d708c
#define TARGET_ITER_SET FUN_001d6f98
#define TARGET_CLOSER FUN_001d6fa8
#define HST_SHARING_MAIN
#include "hst/target_list.h"


enum { STATUS_FULL = 100, STATUS_DONE = 7, TALK_DISABLED = 4 };

struct Behind;
struct Avatar {
    virtual void v0();
#define V(n) virtual void v##n();
    V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
    V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36)
#undef V
    virtual const Vec4 *GetPos();
};

extern "C" {
extern Avatar *DAT_003f3450;
extern void *DAT_003f3610;
extern float DAT_0039278c;      /* 3.0, distance at which the mark shows */
const ViewMatrix *FUN_0009573c(Avatar *);
float FUN_00022500(const Vec4 *, const Vec4 *);
TargetIter FUN_001dc50c(TargetIter, TargetIter, Behind);
int FUN_0023a2b0(int, int, int *);
int FUN_0023a3c0(int, int, int *);
void *FUN_0029a220(Target *);
void FUN_002352dc(void *, void *, int);
void FUN_002352e8(void *, int);
}

/* True for a target within the view angle of the player. */
struct InFront {
    ViewMatrix view;
    float angle;
    InFront(const ViewMatrix &v, float a) : view(v), angle(a) {}
    InFront(const InFront &);
};

/* std::not1 of it. */
struct Behind {
    InFront pred;
    Behind(const InFront &p) : pred(p) {}
};

inline void RemoveBehind(TargetList &list, const ViewMatrix &view)
{
    list.erase(FUN_001dc50c(list.begin(), list.end(), Behind(InFront(view, 3.14159265f))), list.end());
}

extern "C" void FUN_001d725c(LobbyStage *self)
{
    bool shown = false;
    if (self->group->busy == 0 && !self->hidden && !self->locked && !self->talking && !self->appealing &&
        self->mode != TALK_DISABLED) {
        ViewMatrix view = *FUN_0009573c(DAT_003f3450);
        TargetList list(self->targets);
        RemoveBehind(list, view);
        if (list.Size() != 0) {
            TargetIter it = Nearest(list, view.r3);
            if (it != list.end()) {
                Target *target = *it.p;
                Vec4 delta = *target->GetPos() - *DAT_003f3450->GetPos();
                float limit = DAT_0039278c * DAT_0039278c;
                if (FUN_00022500(&delta, &delta) < limit) {
                    int status = FUN_0023a2b0(target->row, target->col, 0);
                    if (FUN_0023a3c0(target->row, target->col, 0) == STATUS_FULL)
                        status = STATUS_DONE;
                    FUN_002352dc(DAT_003f3610, FUN_0029a220(target), status);
                    shown = true;
                }
            }
        }
        TARGET_LIST_DTOR(&list, 0);
    }
    if (!shown)
        FUN_002352e8(DAT_003f3610, 0);
}
