/* HSTMATCH module=EBOOT.BIN start=0x002ab180 end=0x002ab3fc symbol=FUN_002ab180 lang=c++ data=0x00302bfc */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/face_view.h"
#include "hst/history_page.h"

extern "C" {
int FUN_00048fc8(void (*)(FaceView *), FaceView *);
void FUN_00059174(Motion *);
void FUN_0005f0d8(Motion *);
bool FUN_001fe0dc(void);
void FUN_001fe0f4(int);
void FUN_002a7b44(FaceView *);
void FUN_002a7fa8(FaceView *);
}

/* Loads the players of the first match one after another and draws those that are there; the partners of a doubles
   match stand side by side. */
extern "C" void FUN_002ab180(HistoryPage *self)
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
                    FUN_00048fc8(FUN_002a7fa8, face);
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
                    FUN_00048fc8(FUN_002a7fa8, face);
                }
            }
            Motion *motion = self->motion;
            if (motion) {
                FUN_00059174(motion);
                FUN_0005f0d8(motion);
            }
        }
        for (int i = 0; i < self->faces; i++)
            FUN_002a7b44(self->face[i]);
    } else {
        if (!FUN_001fe0dc())
            FUN_001fe0f4(1);
        if (self->wait > 1)
            self->wait--;
    }
}
