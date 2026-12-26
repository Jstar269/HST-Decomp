/* HSTMATCH module=EBOOT.BIN start=0x000ee510 end=0x000ee6d4 symbol=FUN_000ee510 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: DAT_002d6cbc is declared volatile, because retail loads each scale again after a store that cannot change it; FUN_000ee44c, which writes the table, is also exact with it. */
enum { ROWS = 3, LAST_ROW = 2 };

struct Rect {
    unsigned color;           /* 0x00 */
    short left;               /* 0x04 */
    short top;                /* 0x06 */
    short right;              /* 0x08 */
    short bottom;             /* 0x0a */
};

/* Edges of a frame in reference units and its opacity in percent. */
struct Frame {
    short left;
    short top;
    short right;
    short bottom;
    short alpha;
};

struct Scale {
    float x;
    float y;
};

struct Origin {
    int left;
    int top;
    int right;
    int bottom;
};

extern "C" {
extern const Frame DAT_002c0880[][ROWS];
extern volatile Scale DAT_002d6cbc[];
extern int DAT_002d6cec;            /* first layout */
extern unsigned DAT_002d6cf0;       /* last layout */
extern Origin DAT_00338b58[];
}

static inline int Clamp(const int &value, const int &lo, const unsigned &hi)
{
    return value < lo ? lo : (value > hi ? hi : value);
}

/* Places one row of a layout on the screen, relative to the measured rectangle. */
extern "C" void FUN_000ee510(Rect *rect, int index, int row, int layout, int last)
{
    const Frame *frame = &DAT_002c0880[Clamp(layout, DAT_002d6cec, DAT_002d6cf0)][row];
    if (last || row != LAST_ROW) {
        rect->left = (float)DAT_00338b58[index].left + (float)frame->left * DAT_002d6cbc[index].x;
        rect->top = (float)DAT_00338b58[index].top + (float)frame->top * DAT_002d6cbc[index].y;
        rect->right = (float)DAT_00338b58[index].right + (float)frame->right * DAT_002d6cbc[index].x;
        rect->bottom = (float)DAT_00338b58[index].bottom + (float)frame->bottom * DAT_002d6cbc[index].y;
        rect->color = (rect->color & 0x00ffffff) | (unsigned char)(frame->alpha * 128 / 100) << 24;
    }
}
