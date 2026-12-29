/* HSTMATCH module=EBOOT.BIN start=0x001c92ac end=0x001c96c0 symbol=FUN_001c92ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: MinElement of hst/target_list.h takes the addresses of its temporary arguments, which gives their retail stack slots. Tried: references and values in one to seven layers at inline depths 3 to 8, which give other slots or fewer words. */
/* Looks for the nearest target in front of the player and shows or hides its name display: the display opens when
   the target is within 1.5 (and the caller allows it) and closes when no target is left. */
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

struct NotVisible;

struct Player {
    char pad00[0xe0];
    int names[1];               /* 0xe0 */
};
extern "C" {
extern Player *DAT_0034a118;
extern void *DAT_0034a2e0;
extern float DAT_002eaa34;      /* distance at which the name shows */
const ViewMatrix *FUN_00093818(Player *);
TargetIter FUN_001ce054(TargetIter, TargetIter, NotVisible);
void *FUN_00288f2c(int *, int *);
void FUN_00225b00(void *, int, int, void *, int);
void FUN_00225b6c(void *, int);
}

/* True for a target of the wanted kind that the player looks at. */
struct Visible {
    ViewMatrix view;
    int kind;
    Visible(const ViewMatrix &v, int k)
    {
        view = v;
        kind = k;
    }
    Visible(const Visible &);
};

/* std::not1 of it. */
struct NotVisible {
    Visible pred;
    NotVisible(const Visible &p) : pred(p) {}
};

inline void RemoveHidden(TargetList &list, const ViewMatrix &view, const int &kind)
{
    list.erase(FUN_001ce054(list.begin(), list.end(), NotVisible(Visible(view, kind))), list.end());
}

extern "C" void FUN_001c92ac(LobbyStage *self, int hidden)
{
    bool near = false;
    bool found = false;
    {
        ViewMatrix view = *FUN_00093818(DAT_0034a118);
        TargetList list(self->targets);
        RemoveHidden(list, view, self->kind);
        if (list.Size() != 0) {
            TargetIter it = Nearest(list, view.r3);
            if (it != list.end()) {
                found = true;
                Vec4 d = view.r3 - *(*it.p)->GetPos();
                if (d.x * d.x + d.z * d.z < DAT_002eaa34 * DAT_002eaa34)
                    near = true;
            }
        }
        TARGET_LIST_DTOR(&list, 0);
    }
    bool shown = hidden ? false : near;
    if (shown != self->nameShown) {
        if (shown) {
            int part = 0;
            void *name = FUN_00288f2c(DAT_0034a118->names, &part);
            FUN_00225b00(DAT_0034a2e0, 0, part, name, 1);
        }
        self->nameShown = near;
    }
    if (self->targetFound != found) {
        if (!found)
            FUN_00225b6c(DAT_0034a2e0, 0);
        self->targetFound = found;
    }
}
