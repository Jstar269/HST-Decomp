/* HSTMATCH module=EBOOT.BIN start=0x0018ad0c end=0x0018b1d0 symbol=FUN_0018ad0c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Types the text of the talk window: scrolls the window up to the current line, then copies one, or three, more
   characters per frame out of the message. Control characters start and end small text (7, 8, 11), '\n' starts the next
   line and the terminating 0 ends the message. */
#include "hst/pad_state.h"

enum {
    SPEED_SLOW = 0, SPEED_NORMAL = 1, SPEED_FAST = 2, CHARS_PER_STEP = 3, PAGE_LINES = 2, LINE_SIZE = 1024,
    CODE_SMALL = 7, CODE_SMALL_END = 8, CODE_LARGE = 11, STATE_WAIT = 2
};

struct TextBox {
    char pad00[0x64];
    float y;                /* 0x64 */
};

struct TalkWindow {
    char pad00[0x5c];
    int shown;              /* 0x5c characters of the line on screen */
    int wait;               /* 0x60 frames until the next character */
    int line;               /* 0x64 */
    char pad68[0x6c - 0x68];
    bool finished;          /* 0x6c */
    bool player;            /* 0x6d the player leads this talk */
    bool quick;             /* 0x6e */
    char pad6f;
    bool skip;              /* 0x70 */
    char pad71[0x7c - 0x71];
    TextBox *text;          /* 0x7c */
    TextBox *ruby;          /* 0x80 */
    char pad84[0x8c - 0x84];
    float textY;            /* 0x8c */
    char pad90[0x98 - 0x90];
    const char *message;    /* 0x98 */
    char lines[3][LINE_SIZE]; /* 0x9c */

    char &At(int row, int column) { return lines[row][column]; }
};

struct Options {
    char pad000[0x134];
    int textSpeed;          /* 0x134 */
};

extern "C" {
extern float DAT_002e0b80;    /* 17.5, height of a line */
extern float DAT_002e0b84;    /* 4.0 */
extern float DAT_002e0b88;    /* 35.0 */
extern int DAT_002e0b8c;      /* wait at the end of a line */
extern int DAT_002e0b90;
extern const char DAT_002e0b94[];   /* "lobby_text" */
extern PadState *DAT_002cfc8c;
extern char DAT_0034179c[];
void *FUN_00011090(void *out, const void *in, unsigned size);
void FUN_0018aa0c(TalkWindow *, int state);
void FUN_001b28f0(void *sound, const char *name);
Options *FUN_0022cd60(void);
}

static inline bool IsPressed()
{
    return DAT_002cfc8c->byte8b.st1 != 0;
}

static inline bool WantsSkip(TalkWindow *self)
{
    return !IsPressed() || self->skip;
}

extern "C" void FUN_0018ad0c(TalkWindow *self)
{
    float limit;
    int speed = FUN_0022cd60()->textSpeed;
    if (!self->player)
        speed = SPEED_NORMAL;
    int count = 1;
    int interval = 0;
    switch (speed) {
    case SPEED_SLOW:
        interval = 1;
        break;
    case SPEED_NORMAL:
        break;
    case SPEED_FAST:
        count = 3;
        break;
    }
    float scroll = self->quick ? DAT_002e0b88 : DAT_002e0b84;
    if (self->wait > 0) {
        self->wait--;
        return;
    }
    limit = self->textY - DAT_002e0b80 * (float)(self->line - 1);
    TextBox *text = self->text;
    if (text->y > limit) {
        text->y = text->y - scroll;
        self->ruby->y = self->ruby->y - scroll;
        return;
    }
    int i;
    bool skip = false;
    if (self->player) {
        if (WantsSkip(self))
            skip = true;
    }
    for (i = 0; i < count * CHARS_PER_STEP || skip; i++) {
        if (skip) {
            limit = self->textY - DAT_002e0b80 * (float)(self->line - 1);
            TextBox *text = self->text;
            if (text->y > limit) {
                text->y = text->y - scroll;
                self->ruby->y = self->ruby->y - scroll;
                continue;
            }
        }
        self->wait = self->shown % 2 ? interval : 0;
        self->shown++;
        FUN_00011090(self->lines[self->line], self->message, self->shown + 1);
        char c = self->lines[self->line][self->shown];
        if (c == '/' || c == '_') {
            i = i / CHARS_PER_STEP * CHARS_PER_STEP + 1;
        } else if (c == CODE_SMALL || (self->shown == 1 && self->lines[self->line][0] == CODE_SMALL)) {
            i = i / CHARS_PER_STEP * CHARS_PER_STEP;
        } else if (c == CODE_LARGE || (self->shown == 1 && self->lines[self->line][0] == CODE_LARGE)) {
            i = i / CHARS_PER_STEP * CHARS_PER_STEP + (self->line == 0 && self->shown == 1);
        } else if (c == CODE_SMALL_END || (self->shown == 1 && self->lines[self->line][0] == CODE_SMALL_END)) {
            i = i / CHARS_PER_STEP * CHARS_PER_STEP - 1 + (self->line == 0 && self->shown == 1);
        } else if (c == '\0') {
            self->message += self->shown;
            self->shown = 0;
            if (self->player)
                self->wait = self->quick ? DAT_002e0b8c : 0;
            else
                self->wait = self->quick ? DAT_002e0b90 : 0;
            self->finished = true;
            FUN_0018aa0c(self, STATE_WAIT);
            break;
        } else if (c == '\n') {
            self->wait = self->quick ? DAT_002e0b8c : 0;
            self->shown++;
            self->lines[self->line][self->shown] = '\0';
            self->message += self->shown;
            self->shown = 0;
            self->line++;
            if (self->line % PAGE_LINES == 0) {
                self->line = 0;
                FUN_0018aa0c(self, STATE_WAIT);
                break;
            }
            if (!skip)
                break;
        }
        self->lines[self->line][self->shown] = '\0';
    }
    FUN_001b28f0(DAT_0034179c, DAT_002e0b94);
}
