/* The unit of the progress bar: the layout of its frame, its update, and with them the destructors, the virtual function tables and the
 * compiler's thunks of its three classes. The functions stand here because each thunk is an object function of its own: every source of
 * the unit includes this text and claims one of them. */
#ifndef HST_PROGRESS_BAR_UNIT_H
#define HST_PROGRESS_BAR_UNIT_H

#include "hst/sprite_group.h"

/* Sprites of a bar, counted from its first one. */
enum { BAR_FRAME = 0, BAR_LEFT = 3, BAR_MIDDLE = 4, BAR_RIGHT = 5, BAR_NUMBER = 8, BAR_SIGN = 9 };

#define EASE 0.16f          /* part of the way to the goal the value moves each time */
#define ROUND_UP 0.0005f
#define EMPTY 0.001f        /* below this the filled part is not drawn */
#define END_MARGIN 16
#define FRAME_MARGIN 8

/* The limits of the filled part, and the function that hides a sprite or shows it. The limits are volatile for
   ProgressBar::Update only, whose two sources carry the MATCH-PENDING marker. */
extern "C" {
#ifdef HST_SHARING_MAIN
extern volatile float DAT_003801b4, DAT_003801b8;
#define FILLED_LOW DAT_003801b4
#define FILLED_HIGH DAT_003801b8
#define Hide FUN_00105470
#else
extern volatile float DAT_002d9368, DAT_002d936c;
#define FILLED_LOW DAT_002d9368
#define FILLED_HIGH DAT_002d936c
#define Hide FUN_000ffb3c
#endif
void Hide(SpriteNode *, int);
}

/* Puts the nine sprites of the frame around the box (x, y, w, h). The corners keep their size, the edges are stretched between them. */
#pragma push
#pragma opt_strength_reduction off
void WakuForProgressBar::Layout(short x, short y, short w, short h, int order, int first, int n)
{
    if (count <= 0)
        PrintLog("ERROR: WakuForProgressBar::Layout(): sprite not found.\n");
    for (int i = 0; i < n; ++i) {
        Hide(GetSprite(first + i), 0);
        GetSprite(first + i)->order = order;
        switch (i) {
        case 0:
            GetSprite(first)->MoveTo(x, y);
            break;
        case 1: {
            GetSprite(first + 2)->MoveTo((x + w) - Sprite(first + 2)->Width(), y);
            break;
        }
        case 2:
            GetSprite(first + 1)->x0 = GetSprite(first)->x1;
            GetSprite(first + 1)->x1 = GetSprite(first + 2)->x0;
            GetSprite(first + 1)->MoveY(y);
            break;
        case 3: {
            GetSprite(first + 6)->MoveTo(x, (y + h) - Sprite(first + 6)->Height());
            break;
        }
        case 4: {
            GetSprite(first + 8)->MoveTo((x + w) - Sprite(first + 8)->Width(), (y + h) - Sprite(first + 8)->Height());
            break;
        }
        case 5: {
            GetSprite(first + 7)->x0 = GetSprite(first + 6)->x1;
            GetSprite(first + 7)->x1 = GetSprite(first + 8)->x0;
            GetSprite(first + 7)->MoveY((y + h) - Sprite(first + 7)->Height());
            break;
        }
        case 6:
            GetSprite(first + 3)->MoveX(x);
            GetSprite(first + 3)->y0 = GetSprite(first)->y1;
            GetSprite(first + 3)->y1 = GetSprite(first + 6)->y0;
            break;
        case 7: {
            GetSprite(first + 5)->MoveX((x + w) - Sprite(first + 5)->Width());
            GetSprite(first + 5)->y0 = GetSprite(first + 2)->y1;
            GetSprite(first + 5)->y1 = GetSprite(first + 8)->y0;
            break;
        }
        case 8:
            GetSprite(first + 4)->x0 = GetSprite(first + 3)->x1;
            GetSprite(first + 4)->x1 = GetSprite(first + 5)->x0;
            GetSprite(first + 4)->y0 = GetSprite(first + 3)->y0;
            GetSprite(first + 4)->y1 = GetSprite(first + 5)->y1;
            break;
        }
    }
}
#pragma pop

static inline float Limit(float v, const volatile float &lo, const volatile float &hi)
{
    float r = lo;
    if (v < lo)
        return r;
    r = hi;
    if (v > hi)
        return r;
    return v;
}

/* Moves the value towards its goal, stretches the filled part to it and writes the percentage. */
void ProgressBar::Update()
{
    int first = this->first;
    if (GetSprite(first)->flags & 3)
        return;
    value += EASE * (goal - value);
    float filled = 0.0f;
    float range = high - low;
    if (range > 0.0f)
        filled = Limit(ROUND_UP + value / range, FILLED_LOW, FILLED_HIGH);
    int fill = (int)((float)this->width * filled);
    int widest = Sprite(first + BAR_LEFT)->Width() + Sprite(first + BAR_RIGHT)->Width();
    fill -= END_MARGIN;
    widest = fill < widest ? widest : fill;
    if (filled < EMPTY) {
        Hide(GetSprite(first + BAR_LEFT), true);
        Hide(GetSprite(first + BAR_MIDDLE), true);
        Hide(GetSprite(first + BAR_RIGHT), true);
    } else {
        Hide(GetSprite(first + BAR_LEFT), false);
        Hide(GetSprite(first + BAR_MIDDLE), false);
        Hide(GetSprite(first + BAR_RIGHT), false);
        GetSprite(first + BAR_LEFT)->MoveTo(GetSprite(first)->x0 + FRAME_MARGIN, GetSprite(first)->y0 + FRAME_MARGIN);
        GetSprite(first + BAR_RIGHT)->MoveTo(widest + GetSprite(first + BAR_LEFT)->x0 - Sprite(first + BAR_RIGHT)->Width(),
                                                GetSprite(first + BAR_LEFT)->y0);
        GetSprite(first + BAR_MIDDLE)->x0 = GetSprite(first + BAR_LEFT)->x1;
        GetSprite(first + BAR_MIDDLE)->y0 = GetSprite(first + BAR_LEFT)->y0;
        GetSprite(first + BAR_MIDDLE)->x1 = GetSprite(first + BAR_RIGHT)->x0;
        GetSprite(first + BAR_MIDDLE)->y1 = GetSprite(first + BAR_RIGHT)->y1;
    }
    SetNumber( 100.0f * filled, 0);
    SpriteNode *number = GetSprite(first + BAR_NUMBER);
    SpriteNode *sign = GetSprite(first + BAR_SIGN);
    sign->MoveTo(number->x1, number->y0 + (number->Height() - sign->Height()) / 2);
    GetSprite(first + BAR_SIGN)->ShiftX(4);
}

#endif
