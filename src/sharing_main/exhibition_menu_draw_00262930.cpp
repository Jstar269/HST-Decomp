/* HSTMATCH module=hstp_trans_main.prx start=0x00262930 end=0x00262c00 symbol=FUN_00262930 lang=c++ */
/* Reconstruction by an AI agent: port of exhibition_menu_draw_002525dc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/exhibition_menu.h"

#define FACE_BY_LOT 15
#define FACE_SIZE 1.0625f

extern "C" {
extern bool DAT_003a490c;               /* one picture stands for both players */
extern bool DAT_003a490d;               /* the character is drawn by lot */
extern bool DAT_003a490e;               /* so is the rival */
extern int DAT_003f3ab0, DAT_003f3ab4;  /* pictures of the character and the rival */
void FUN_000f3588(FaceTexture *texture, Picture *part, float x, float y, float size, int cellX, int cellY, float sizeX, float sizeY);
float FUN_000f3560(float from, float to, float rate, float near);
void FUN_00108aec(ExhibitionMenu *);
}

/* Draws the faces of the players behind the layers of the menu. */
extern "C" void FUN_00262930(ExhibitionMenu *self)
{
    int face[2] = {DAT_003f3ab0, DAT_003f3ab4};
    if (DAT_003a490d)
        face[0] = FACE_BY_LOT;
    if (DAT_003a490e)
        face[1] = FACE_BY_LOT;
    FUN_000f3588(self->coverTexture, self->item[ITEM_COVER], 0.0f, 0.0f, 1.0f, 0, 0, 1.0f, 1.0f);
    if (DAT_003a490c) {
        Layer *layer = self->layer[LAYER_FACE_SINGLE];
        if (layer->alpha > 0.0f)
            FUN_000f3588(self->faceTexture[face[0]], self->item[ITEM_BACK], layer->mat[3][0], layer->mat[3][1], FACE_SIZE, 0, 0, 1.0f, 1.0f);
    } else if (self->layer[LAYER_FACE_PAIR]->alpha > 0.0f) {
        if (self->PicksRival())
            self->faceX = FUN_000f3560(self->faceX, 0.0f, 0.5f, 0.1f);
        else
            self->faceX = FUN_000f3560(self->faceX, 101.0f, 0.5f, 0.1f);
        for (int i = 0; i < (self->PicksRival() && !self->OnPickedRow() ? 2 : 1); i++) {
            float x = i == 0 ? self->faceX : 0.0f;
            Layer *layer = self->layer[LAYER_FACE_PAIR];
            FUN_000f3588(self->faceTexture[face[i]], self->item[ITEM_BACK + 1 + i], layer->mat[3][0] + x, layer->mat[3][1], FACE_SIZE, 0, 0, 1.0f, 1.0f);
        }
    }
    FUN_00108aec(self);
    if (self->face)
        self->face->Draw();
}
