/* HSTMATCH module=EBOOT.BIN start=0x0010ba20 end=0x0010bc70 symbol=FUN_0010ba20 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): typed item access, each direction a pair of masks in an array; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_list.h"

/* Pad button masks of the two cursor directions (orient 1: up/down, otherwise left/right). */
#define BUTTON_UP 0x10
#define BUTTON_RIGHT 0x20
#define BUTTON_DOWN 0x40
#define BUTTON_LEFT 0x80
#define KEY_REPEAT_WINDOW 2
#define KEY_REPEAT_LIMIT 9

extern void *DAT_002cfc8c;  /* pad state */
extern void FUN_0001e23c(void *p, int a, int b);
extern int FUN_0001ea64(void *p, void *key, int mask, int n, int m);

/* Item `idx` of the list. */
static inline ModeItem *ItemAt(ModeList *list, int idx)
{
    return list->items[idx];
}

/* True while the direction's button is held (with key repeat tracked in `key`). */
static inline int Play(void *p, int *key, int mask)
{
    return FUN_0001ea64(p, key, mask, KEY_REPEAT_WINDOW, KEY_REPEAT_LIMIT);
}

/* Each direction has a button mask followed by its stick mask. */
static inline void SetDirection(int *keys, int direction)
{
    *keys++ = direction;
    *keys = direction << 12;
}

/* Step `cursor` back or forward on a pad press (wrapping when `wrap` is set); returns 1 when it moved. */
int FUN_0010ba20(ModeList *self, int *cursor, int count, int wrap)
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
    if (Play(DAT_002cfc8c, &self->keys[4], down[0]) != 0) {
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
            FUN_0001e23c(DAT_002cfc8c, BUTTON_LEFT, 1);
            FUN_0001e23c(DAT_002cfc8c, BUTTON_LEFT, 1);
        }
    } else if (Play(DAT_002cfc8c, &self->keys[6], up[0]) != 0) {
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
            FUN_0001e23c(DAT_002cfc8c, BUTTON_RIGHT, 1);
            FUN_0001e23c(DAT_002cfc8c, BUTTON_RIGHT, 1);
        }
    }
    return result;
}
