/* HSTMATCH module=hstp_trans_main.prx start=0x000f3bd8 end=0x000f3d9c symbol=FUN_000f3bd8 lang=c++ */
/* Reconstruction by an AI agent: port of vertex_color_pack_000ee510.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: DAT_0037da94 is declared volatile, because retail loads each scale again after a store that cannot change it; FUN_000f3b14, which writes the table, is also exact with it. */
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
extern const Frame DAT_002d0af0[][ROWS];
extern volatile Scale DAT_0037da94[];
extern int DAT_0037dac4;            /* first layout */
extern unsigned DAT_0037dac8;       /* last layout */
extern Origin DAT_003e1e98[];
}

static inline int Clamp(const int &value, const int &lo, const unsigned &hi)
{
    return value < lo ? lo : (value > hi ? hi : value);
}

/* Places one row of a layout on the screen, relative to the measured rectangle. */
extern "C" void FUN_000f3bd8(Rect *rect, int index, int row, int layout, int last)
{
    const Frame *frame = &DAT_002d0af0[Clamp(layout, DAT_0037dac4, DAT_0037dac8)][row];
    if (last || row != LAST_ROW) {
        rect->left = (float)DAT_003e1e98[index].left + (float)frame->left * DAT_0037da94[index].x;
        rect->top = (float)DAT_003e1e98[index].top + (float)frame->top * DAT_0037da94[index].y;
        rect->right = (float)DAT_003e1e98[index].right + (float)frame->right * DAT_0037da94[index].x;
        rect->bottom = (float)DAT_003e1e98[index].bottom + (float)frame->bottom * DAT_0037da94[index].y;
        rect->color = (rect->color & 0x00ffffff) | (unsigned char)(frame->alpha * 128 / 100) << 24;
    }
}
