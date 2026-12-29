/* HSTMATCH module=hstp_trans_main.prx start=0x00111bf8 end=0x00111f00 symbol=FUN_00111bf8 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_0010ba20.c from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); corrected by an AI agent (Claude Code, claude-opus-5-6): each direction a pair of masks in an array; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_list.h"

#define BUTTON_UP 0x10
#define BUTTON_RIGHT 0x20
#define BUTTON_DOWN 0x40
#define BUTTON_LEFT 0x80
#define KEY_REPEAT_WINDOW 2
#define KEY_REPEAT_LIMIT 9

extern void *DAT_003751d4;
extern const char DAT_002d0090[];
extern const char DAT_002d005c[];
extern const char DAT_002d0050[];
extern void FUN_00110f4c(const char *, ...);
extern void FUN_0001de88(void *p, int a, int b);
extern int FUN_0001e6b0(void *p, void *key, int mask, int n, int m);

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00110f4c(DAT_002d0090, txt, DAT_002d0050, line); for (;;) {} } } while (0)

static inline ModeItem *ItemAt(ModeList *list, int idx)
{
    HST_ASSERT(idx >= 0 && idx < list->item_count, DAT_002d005c, 1019);
    return list->items[idx];
}

/* True while the direction's button is held (with key repeat tracked in `key`). */
static inline int Play(void *p, int *key, int mask)
{
    return FUN_0001e6b0(p, key, mask, KEY_REPEAT_WINDOW, KEY_REPEAT_LIMIT);
}

/* Each direction has a button mask followed by its stick mask. */
static inline void SetDirection(int *keys, int direction)
{
    *keys++ = direction;
    *keys = direction << 12;
}

/* Step `cursor` back or forward on a pad press (wrapping when `wrap` is set); returns 1 when it moved. */
int FUN_00111bf8(ModeList *self, int *cursor, int count, int wrap)
{
    ModeItem *item;
    int idx;
    int mode;
    int result = 0;
    int down[2], up[2];

    mode = self->mode;
    idx = self->first;
    switch (mode) {
    case 1:
        item = ItemAt(self, idx);
        break;
    case 2:
        idx += 2;
        item = ItemAt(self, idx);
        break;
    case 0:
    default:
        idx += 1;
        item = ItemAt(self, idx);
        break;
    }
    if ((item->flags & MODE_ITEM_LOCKED) != 0)
        return 0;
    if (self->orient == 1) {
        SetDirection(down, BUTTON_UP);
        SetDirection(up, BUTTON_DOWN);
    } else {
        SetDirection(down, BUTTON_LEFT);
        SetDirection(up, BUTTON_RIGHT);
    }
    if (Play(DAT_003751d4, &self->keys[4], down[0]) != 0) {
        if (wrap != 0) {
            *cursor = (*cursor - 1 + count) % count;
            result = 1;
        } else {
            if (*cursor > 0) {
                *cursor = *cursor - 1;
                result = 1;
            }
        }
        if (*cursor == 0) {
            FUN_0001de88(DAT_003751d4, BUTTON_LEFT, 1);
            FUN_0001de88(DAT_003751d4, BUTTON_LEFT, 1);
        }
    } else if (Play(DAT_003751d4, &self->keys[6], up[0]) != 0) {
        if (wrap != 0) {
            *cursor = (*cursor + 1) % count;
            result = 1;
        } else {
            if (*cursor < count - 1) {
                *cursor = *cursor + 1;
                result = 1;
            }
        }
        if (*cursor == count - 1) {
            FUN_0001de88(DAT_003751d4, BUTTON_RIGHT, 1);
            FUN_0001de88(DAT_003751d4, BUTTON_RIGHT, 1);
        }
    }
    return result;
}
