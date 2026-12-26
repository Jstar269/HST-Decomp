/* HSTMATCH module=EBOOT.BIN start=0x002a8fbc end=0x002a9114 symbol=FUN_002a8fbc lang=c++ */
/* Reconstruction by an AI agent: port of scroll_menu_move_002b8778.cpp from the other module, addresses taken from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern const int DAT_00302be0;
unsigned char FUN_001fe080(int *, int, int);
void FUN_002a9114(ScrollMenu *, int, int);
}

extern "C" void FUN_002a8fbc(ScrollMenu *self)
{
    unsigned char up = FUN_001fe080(&self->in_up, 0x10, 0x300);
    unsigned char down = FUN_001fe080(&self->in_down, 0x40, 0x300);
    FUN_001fe080(&self->in_left, 0x80, 0x300);
    FUN_001fe080(&self->in_right, 0x20, 0x300);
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
                if (prevCursor < min(self->count, DAT_00302be0) - 1) {
                    self->cursor++;
                } else if (prevScroll < self->count - 5) {
                    self->scroll++;
                }
            }
        }
    }
    if (self->scroll != prevScroll || self->cursor != prevCursor) {
        FUN_002a9114(self, self->unk30c0, 1);
    }
}
