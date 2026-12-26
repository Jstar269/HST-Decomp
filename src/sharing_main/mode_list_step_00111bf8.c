/* HSTMATCH module=hstp_trans_main.prx start=0x00111bf8 end=0x00111f00 symbol=FUN_00111bf8 lang=c99 */
/* Reconstruction by an AI agent: port of FUN_0010ba20.c from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; MATCH-PENDING matching idiom: the two sound-mask objects are volatile (unused second word kept in memory) and the inline helper takes a plain struct pointer; names and types await human review. */
#include "hst/types.h"
#include "hst/mode_list.h"

#define BUTTON_UP 0x10
#define BUTTON_RIGHT 0x20
#define BUTTON_DOWN 0x40
#define BUTTON_LEFT 0x80
#define KEY_REPEAT_WINDOW 2
#define KEY_REPEAT_LIMIT 9

struct Snd {
    int mask;
    int alt;
};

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

static inline int Play(void *p, int *key, struct Snd *snd)
{
    return FUN_0001e6b0(p, key, snd->mask, KEY_REPEAT_WINDOW, KEY_REPEAT_LIMIT);
}

int FUN_00111bf8(ModeList *self, int *cursor, int count, int wrap)
{
    ModeItem *item;
    int idx;
    int mode;
    int result = 0;
    volatile struct Snd down, up;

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
        down.mask = BUTTON_UP;
        down.alt = BUTTON_UP << 12;
        up.mask = BUTTON_DOWN;
        up.alt = BUTTON_DOWN << 12;
    } else {
        down.mask = BUTTON_LEFT;
        down.alt = BUTTON_LEFT << 12;
        up.mask = BUTTON_RIGHT;
        up.alt = BUTTON_RIGHT << 12;
    }
    if (Play(DAT_003751d4, &self->keys[4], (struct Snd *)&down) != 0) {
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
    } else if (Play(DAT_003751d4, &self->keys[6], (struct Snd *)&up) != 0) {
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
