/* HSTMATCH module=EBOOT.BIN start=0x00114190 end=0x001142b0 symbol=FUN_00114190 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): typed structs, a list with push_back and an aggregate for the request in place of raw offsets, a goto and a zeroing loop; exact match verified; names and types await human review. MATCH-PENDING matching idiom: a switch with one case where an if would do. */
struct Tag {};

/* Kinds of window. */
enum { WINDOW_PLAIN, WINDOW_BIG, WINDOW_CONFIRM, WINDOW_CANCEL, WINDOW_PROGRESS, WINDOW_ICON, WINDOW_NEXT };

/* What a window is asked to show. */
struct Request {
    unsigned kind;
    const char *text;
    const char *more;
    unsigned flags;
};

struct Sprite {
    char pad00[0xe];
    unsigned short flags;       /* 0x0e bits 0 and 1: not drawn */
};

struct Pane {
    char pad00[0x10];
    Sprite **sprites;           /* 0x10 */
    int count;                  /* 0x14 */

    Sprite *GetSprite(int i) const { return sprites[i]; }
};

inline void *operator new(unsigned, void *p) { return p; }

struct RequestList;
extern "C" void FUN_0011605c(RequestList *, const Request *, Tag);

struct RequestList {
    Request *data;
    unsigned size;
    unsigned capacity;

    void Grow(const Request &x, const Tag &tag) { FUN_0011605c(this, &x, tag); }
    void push_back(const Request &x)
    {
        if (size < capacity) {
            new (data + size) Request(x);
            size++;
        } else {
            Grow(x, Tag());
        }
    }
};

/* The part of the window this function needs; the whole one is in dialog_window_open_001142b0.cpp. */
struct Window {
    char pad00[0x54];
    Pane *text;                 /* 0x54 */
    char pad58[0x68 - 0x58];
    unsigned kind;              /* 0x68 */
    unsigned flags;             /* 0x6c */
    char pad70[0x8c - 0x70];
    RequestList requests;       /* 0x8c */
};

extern "C" void FUN_001142b0(Window *, unsigned kind, const char *text, const char *more, unsigned flags);

/* Shows a text in the window. While the window still shows a big text, a request that may wait is put into the list instead. */
extern "C" void FUN_00114190(Window *self, unsigned kind, const char *text, const char *more, unsigned flags)
{
    switch (kind) {
    case WINDOW_NEXT:
        flags |= 0xd;
        break;
    }
    if ((flags & 1) && ((self->text->GetSprite(0)->flags & 3) == 0 || self->requests.size != 0) && self->kind == WINDOW_BIG
        && (self->flags & 2) == 0) {
        Request request = {kind, text, more, flags};
        self->requests.push_back(request);
    } else {
        FUN_001142b0(self, kind, text, more, flags);
    }
}
