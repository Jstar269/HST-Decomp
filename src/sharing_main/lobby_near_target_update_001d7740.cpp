/* HSTMATCH module=hstp_trans_main.prx start=0x001d7740 end=0x001d7b54 symbol=FUN_001d7740 lang=c++ */
/* Reconstruction by an AI agent: port of lobby_near_target_update_001c92ac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/lobby_near_target_update_001c92ac.cpp. Tried: references and values in one to seven layers at inline depths 3 to 8, which give other slots or fewer words. */
/* Looks for the nearest target in front of the player and shows or hides its name display: the display opens when
   the target is within 1.5 (and the caller allows it) and closes when no target is left. */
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

struct NotVisible;

struct Player {
    char pad00[0xe0];
    int names[1];               /* 0xe0 */
};
extern "C" {
extern Player *DAT_003f3450;
extern void *DAT_003f3610;
extern float DAT_00392790;      /* distance at which the name shows */
const ViewMatrix *FUN_0009573c(Player *);
TargetIter FUN_001dc730(TargetIter, TargetIter, NotVisible);
void *FUN_0029a6c8(int *, int *);
void FUN_00235074(void *, int, int, void *, int);
void FUN_002350e0(void *, int);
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
    list.erase(FUN_001dc730(list.begin(), list.end(), NotVisible(Visible(view, kind))), list.end());
}

extern "C" void FUN_001d7740(LobbyStage *self, int hidden)
{
    bool near = false;
    bool found = false;
    {
        ViewMatrix view = *FUN_0009573c(DAT_003f3450);
        TargetList list(self->targets);
        RemoveHidden(list, view, self->kind);
        if (list.Size() != 0) {
            TargetIter it = Nearest(list, view.r3);
            if (it != list.end()) {
                found = true;
                Vec4 d = view.r3 - *(*it.p)->GetPos();
                if (d.x * d.x + d.z * d.z < DAT_00392790 * DAT_00392790)
                    near = true;
            }
        }
        TARGET_LIST_DTOR(&list, 0);
    }
    bool shown = hidden ? false : near;
    if (shown != self->nameShown) {
        if (shown) {
            int part = 0;
            void *name = FUN_0029a6c8(DAT_003f3450->names, &part);
            FUN_00235074(DAT_003f3610, 0, part, name, 1);
        }
        self->nameShown = near;
    }
    if (self->targetFound != found) {
        if (!found)
            FUN_002350e0(DAT_003f3610, 0);
        self->targetFound = found;
    }
}
