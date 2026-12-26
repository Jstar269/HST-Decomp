/* HSTMATCH module=hstp_trans_main.prx start=0x002b8778 end=0x002b88d0 symbol=FUN_002b8778 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
template <class T>
static inline const T &min(const T &a, const T &b)
{
    return a < b ? a : b;
}

struct ScrollMenu {
    char pad0000[0x103c];
    unsigned char active;
    char pad103d[0x30c0 - 0x103d];
    int unk30c0;
    char pad30c4;
    unsigned char locked;
    char pad30c6[2];
    int cursor;
    int scroll;
    int count;
    int in_up;
    int in_down;
    int in_left;
    int in_right;
};

extern "C" {
extern const int DAT_003abcbc;
unsigned char FUN_0020c850(int *, int, int);
void FUN_002b88d0(ScrollMenu *, int, int);
}

extern "C" void FUN_002b8778(ScrollMenu *self)
{
    unsigned char up = FUN_0020c850(&self->in_up, 0x10, 0x300);
    unsigned char down = FUN_0020c850(&self->in_down, 0x40, 0x300);
    FUN_0020c850(&self->in_left, 0x80, 0x300);
    FUN_0020c850(&self->in_right, 0x20, 0x300);
    int prevScroll = self->scroll;
    int prevCursor = self->cursor;
    if (self->active != 0) {
        if (self->locked == 0) {
            if (up) {
                if (prevCursor > 0) {
                    self->cursor = prevCursor - 1;
                } else if (prevScroll > 0) {
                    self->scroll = prevScroll - 1;
                }
            } else if (down) {
                if (prevCursor < min(self->count, DAT_003abcbc) - 1) {
                    self->cursor++;
                } else if (prevScroll < self->count - 5) {
                    self->scroll++;
                }
            }
        }
    }
    if (self->scroll != prevScroll || self->cursor != prevCursor) {
        FUN_002b88d0(self, self->unk30c0, 1);
    }
}
