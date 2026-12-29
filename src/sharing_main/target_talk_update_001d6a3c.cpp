/* HSTMATCH module=hstp_trans_main.prx start=0x001d6a3c end=0x001d6f98 symbol=FUN_001d6a3c lang=c++ */
/* Reconstruction by an AI agent: port of target_talk_update_001c85a8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/target_talk_update_001c85a8.cpp. Tried only on src/eboot/lobby_near_target_update_001c92ac.cpp: references and values in one to seven layers at inline depths 3 to 8, which give other slots or fewer words. */
/* Starts the talk or the event of the nearest target in front of the player when the talk button is pressed. */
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
#include "hst/pad_state.h"

enum { TARGET_PERSON = 3, TARGET_SHOP = 4, TARGET_EVENT = 5 };
enum { BUTTON_TALK = 0x2000, REGISTER_PARTNER = 11 };

struct NotInView;

struct ModelInfo {
    char pad00[0xf0];
    int id;                     /* 0xf0 */
};

struct AvatarBase {
    virtual void v0();
#define V(n) virtual void v##n();
    V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
    V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    virtual void TurnTo(const Vec4 *position);
    V(31) V(32) V(33)
    virtual void StopMotion();
    V(35) V(36)
#undef V
    virtual const Vec4 *GetPosition();

    char pad04[0x58 - 0x04];
    ModelInfo *model;           /* 0x58 */
    char pad5c[0xe0 - 0x5c];
};

/* A person of the lobby: an avatar that is a target as well. */
struct Avatar : AvatarBase, Target {
    int ModelId() const { return model ? model->id : -1; }
};

struct Game {
    char pad00[0x1324];
    void *registers;            /* 0x1324 */
};

extern "C" {
extern Game *DAT_003e48b4;
extern PadState *DAT_003751d4;
extern Avatar *DAT_003f3450;
extern float DAT_00392780;      /* 60 degrees */
extern const char DAT_00392784[];
int FUN_00138c6c(Game *);
const ViewMatrix *FUN_0009573c(Avatar *);
TargetIter FUN_001dc09c(TargetIter, TargetIter, NotInView);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_0001dc34(PadState *, int);
void FUN_0001de88(PadState *, int, int);
int FUN_00132ae0(int);
void FUN_0013671c(Avatar *, int, int, float);
int *FUN_00157e10(void *, int);
void FUN_002980f8(Target *, const char *, int);
void FUN_0029c450(Target *);
void FUN_0029d66c(int, Target *);
void FUN_001daf64(LobbyStage *);
}

/* True for a target within the view angle of the player. */
struct InView {
    ViewMatrix view;
    float angle;
    InView(const ViewMatrix &v, float a) : view(v), angle(a) {}
    InView(const InView &);
};

/* std::not1 of it. */
struct NotInView {
    InView pred;
    NotInView(const InView &p) : pred(p) {}
};

inline void RemoveOutOfView(TargetList &list, const ViewMatrix &view)
{
    list.erase(FUN_001dc09c(list.begin(), list.end(), NotInView(InView(view, DAT_00392780))), list.end());
}

extern "C" int FUN_001d6a3c(LobbyStage *self)
{
    if (!self->locked && (!DAT_003e48b4 || !FUN_00138c6c(DAT_003e48b4)) && DAT_003751d4->byte8b.st1 == 0) {
        ViewMatrix view = *FUN_0009573c(DAT_003f3450);
        TargetList list(self->targets);
        RemoveOutOfView(list, view);
        if (list.Size() != 0) {
            TargetIter it = Nearest(list, *DAT_003f3450->GetPosition());
            if (it != list.end()) {
                Target *target = *it.p;
                Vec4 delta = *target->GetPos() - *DAT_003f3450->GetPosition();
                float radius = target->radius;
                if (FUN_00022500(&delta, &delta) < radius * radius) {
                    FUN_0001dc34(DAT_003751d4, BUTTON_TALK);
                    FUN_0001de88(DAT_003751d4, BUTTON_TALK, 1);
                    if (target->Type() == TARGET_PERSON) {
                        self->partner = target;
                        Avatar *avatar = static_cast<Avatar *>(target);
                        if (FUN_00132ae0(avatar->ModelId())) {
                            avatar->StopMotion();
                            avatar->TurnTo(&view.r3);
                            FUN_0013671c(avatar, 1, 1, -1.0f);
                        } else {
                            avatar->StopMotion();
                        }
                        *FUN_00157e10(DAT_003e48b4->registers, REGISTER_PARTNER) = 0;
                        FUN_002980f8(target, DAT_00392784, 1);
                    } else if (target->Type() == TARGET_EVENT) {
                        FUN_0029c450(target);
                    } else if (target->Type() == TARGET_SHOP) {
                        FUN_0029d66c(self->kind, target);
                    }
                }
            }
        }
        TARGET_LIST_DTOR(&list, 0);
    }
    if (self->finished)
        FUN_001daf64(self);
    return 0;
}
