/* HSTMATCH module=EBOOT.BIN start=0x0022d49c end=0x0022d67c symbol=FUN_0022d49c lang=c++ */
/* Reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): type pad and cursor state and simplify the no-input path; exact match verified; names and types await human review. */
typedef struct Pad {
    char pad00[0x8b];
    char flags;
} Pad;

typedef struct Cursor {
    char pad00[0x21c];
    int unk21c;
    char pad220[0x14];
    int left;
    int right;
    int lTrigger;
    int rTrigger;
    char pad244[0x10];
    int index;
    char pad258[0x11c];
    int *data;
    int size;
} Cursor;

struct False_22d49c {};

/* Growable range container (data, size, capacity). */
struct Vec_22d49c {
    int *p;
    unsigned size;
    unsigned cap;
};

extern "C" {
extern Pad *DAT_002cfc8c;
extern char DAT_0034179c[];
extern unsigned char FUN_001fe080(int *p, int a, int b);
extern void FUN_000d5304(struct Vec_22d49c *v, int *first, int *last, False_22d49c unk);
extern void FUN_00054554(struct Vec_22d49c *v, char flag);
extern void FUN_0022fcdc(Cursor *self, int a);
extern void FUN_001b1c44(char *p, int a);
extern int FUN_0015de34(int a, int b, int c);
}

enum {
    BUTTON_RIGHT = 0x20,
    BUTTON_LEFT = 0x80,
    BUTTON_L_TRIGGER = 0x100,
    BUTTON_R_TRIGGER = 0x200,
    BUTTON_TRIGGERS = 0x300,
    CURSOR_STEP_SMALL = 1,
    CURSOR_STEP_BIG = 10
};

/* Moves the cursor at +0x254 with left/right (+-1) or the triggers (+-10), then passes it through FUN_0015de34. */
extern "C" void FUN_0022d49c(Cursor *self)
{
    int old;  /* cursor before the step */
    struct Vec_22d49c v;
    False_22d49c unk;
    unsigned char left, right, l_trigger, r_trigger;
    int cursor;

    old = self->index;
    left = FUN_001fe080(&self->left, BUTTON_LEFT, BUTTON_TRIGGERS);
    right = FUN_001fe080(&self->right, BUTTON_RIGHT, BUTTON_TRIGGERS);
    l_trigger = FUN_001fe080(&self->lTrigger, BUTTON_L_TRIGGER, 0);
    r_trigger = FUN_001fe080(&self->rTrigger, BUTTON_R_TRIGGER, 0);
    v.p = 0;
    v.size = 0;
    v.cap = 0;
    FUN_000d5304(&v, self->data,
                 self->data + self->size, unk);
    if (v.size < 2) {
        left = right = l_trigger = r_trigger = 0;
    }
    if (left) {
        self->index = self->index - CURSOR_STEP_SMALL;
    } else if (right) {
        self->index = self->index + CURSOR_STEP_SMALL;
    } else if (l_trigger) {
        self->index = self->index - CURSOR_STEP_BIG;
    } else if (r_trigger) {
        self->index = self->index + CURSOR_STEP_BIG;
    } else {
        if (((DAT_002cfc8c->flags << 28) >> 30) == 0 ||
            ((DAT_002cfc8c->flags << 26) >> 30) == 0) {
            FUN_0022fcdc(self, 0);
            if (((DAT_002cfc8c->flags << 26) >> 30) == 0)
                FUN_001b1c44(DAT_0034179c, 4);
        }
    }
    cursor = self->index;
    if (old != cursor) {
        FUN_001b1c44(DAT_0034179c, 1);
        self->index =
            FUN_0015de34(self->unk21c, self->index, 0);
    }
    FUN_00054554(&v, 0);
}
