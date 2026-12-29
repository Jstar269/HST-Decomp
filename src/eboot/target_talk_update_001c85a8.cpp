/* HSTMATCH module=EBOOT.BIN start=0x001c85a8 end=0x001c8b04 symbol=FUN_001c85a8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: MinElement of hst/target_list.h takes the addresses of its temporary arguments, which gives their retail stack slots. Tried only on src/eboot/lobby_near_target_update_001c92ac.cpp: references and values in one to seven layers at inline depths 3 to 8, which give other slots or fewer words. */
/* Starts the talk or the event of the nearest target in front of the player when the talk button is pressed. */
#pragma inline_depth(8)
#define TARGET_INIT_RANGE FUN_001ce354
#define TARGET_ERASE_RANGE FUN_001cd8dc
#define TARGET_LIST_DTOR FUN_001ce748
#define TARGET_ITER_COPY FUN_001c8c2c
#define TARGET_ITER_NE FUN_001c8c14
#define TARGET_ITER_INC FUN_001c8c00
#define TARGET_ITER_GET FUN_001c8bf8
#define TARGET_ITER_SET FUN_001c8b04
#define TARGET_CLOSER FUN_001c8b14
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
extern Game *DAT_0033b574;
extern PadState *DAT_002cfc8c;
extern Avatar *DAT_0034a118;
extern float DAT_002eaa24;      /* 60 degrees */
extern const char DAT_002eaa28[];
int FUN_0012d76c(Game *);
const ViewMatrix *FUN_00093818(Avatar *);
TargetIter FUN_001cd9c0(TargetIter, TargetIter, NotInView);
float FUN_000224d8(const Vec4 *, const Vec4 *);
void FUN_0001dfe8(PadState *, int);
void FUN_0001e23c(PadState *, int, int);
int FUN_00127870(int);
void FUN_0012b2b0(Avatar *, int, int, float);
int *FUN_0014c384(void *, int);
void FUN_002869cc(Target *, const char *, int);
void FUN_0028ac5c(Target *);
void FUN_0028be78(int, Target *);
void FUN_001cc830(LobbyStage *);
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
    list.erase(FUN_001cd9c0(list.begin(), list.end(), NotInView(InView(view, DAT_002eaa24))), list.end());
}

extern "C" int FUN_001c85a8(LobbyStage *self)
{
    if (!self->locked && (!DAT_0033b574 || !FUN_0012d76c(DAT_0033b574)) && DAT_002cfc8c->byte8b.st1 == 0) {
        ViewMatrix view = *FUN_00093818(DAT_0034a118);
        TargetList list(self->targets);
        RemoveOutOfView(list, view);
        if (list.Size() != 0) {
            TargetIter it = Nearest(list, *DAT_0034a118->GetPosition());
            if (it != list.end()) {
                Target *target = *it.p;
                Vec4 delta = *target->GetPos() - *DAT_0034a118->GetPosition();
                float radius = target->radius;
                if (FUN_000224d8(&delta, &delta) < radius * radius) {
                    FUN_0001dfe8(DAT_002cfc8c, BUTTON_TALK);
                    FUN_0001e23c(DAT_002cfc8c, BUTTON_TALK, 1);
                    if (target->Type() == TARGET_PERSON) {
                        self->partner = target;
                        Avatar *avatar = static_cast<Avatar *>(target);
                        if (FUN_00127870(avatar->ModelId())) {
                            avatar->StopMotion();
                            avatar->TurnTo(&view.r3);
                            FUN_0012b2b0(avatar, 1, 1, -1.0f);
                        } else {
                            avatar->StopMotion();
                        }
                        *FUN_0014c384(DAT_0033b574->registers, REGISTER_PARTNER) = 0;
                        FUN_002869cc(target, DAT_002eaa28, 1);
                    } else if (target->Type() == TARGET_EVENT) {
                        FUN_0028ac5c(target);
                    } else if (target->Type() == TARGET_SHOP) {
                        FUN_0028be78(self->kind, target);
                    }
                }
            }
        }
        TARGET_LIST_DTOR(&list, 0);
    }
    if (self->finished)
        FUN_001cc830(self);
    return 0;
}
