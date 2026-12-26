/* HSTMATCH module=hstp_trans_main.prx start=0x002ba93c end=0x002babb8 symbol=FUN_002ba93c lang=c++ data=0x003abcd8 */
/* Reconstruction by an AI agent: port of history_faces_update_002ab180.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/face_view.h"
#include "hst/history_page.h"

extern "C" {
int FUN_00048d44(void (*)(FaceView *), FaceView *);
void FUN_00059e58(Motion *);
void FUN_0005fec8(Motion *);
bool FUN_0020c8ac(void);
void FUN_0020c8c4(int);
void FUN_002b72d4(FaceView *);
void FUN_002b7738(FaceView *);
}

/* Loads the players of the first match one after another and draws those that are there; the partners of a doubles
   match stand side by side. */
extern "C" void FUN_002ba93c(HistoryPage *self)
{
    if (self->open) {
        if (self->loading) {
            if (self->wait > 0) {
                self->wait--;
                if (self->wait <= 0 && self->first) {
                    bool doubles = self->first->kind >= 3;
                    int order[HISTORY_PLAYERS] = {0, 2, 1, 3};
                    int who = doubles ? order[self->faces] : self->faces;
                    int side = self->faces;
                    FaceView *face = self->face[side];
                    face->player = &self->first->player[who];
                    face->side = side;
                    face->zoomed = doubles;
                    face->loading = 1;
                    face->shown = 0;
                    FUN_00048d44(FUN_002b7738, face);
                }
            } else if (self->face[self->faces]->shown) {
                self->faces++;
                if (self->faces >= self->first->kind) {
                    self->loading = false;
                    self->shown = self->first;
                } else {
                    bool doubles = self->first->kind >= 3;
                    int order[HISTORY_PLAYERS] = {0, 2, 1, 3};
                    int who = doubles ? order[self->faces] : self->faces;
                    int side = self->faces;
                    FaceView *face = self->face[side];
                    face->player = &self->first->player[who];
                    face->side = side;
                    face->zoomed = doubles;
                    face->loading = 1;
                    face->shown = 0;
                    FUN_00048d44(FUN_002b7738, face);
                }
            }
            Motion *motion = self->motion;
            if (motion) {
                FUN_00059e58(motion);
                FUN_0005fec8(motion);
            }
        }
        for (int i = 0; i < self->faces; i++)
            FUN_002b72d4(self->face[i]);
    } else {
        if (!FUN_0020c8ac())
            FUN_0020c8c4(1);
        if (self->wait > 1)
            self->wait--;
    }
}
