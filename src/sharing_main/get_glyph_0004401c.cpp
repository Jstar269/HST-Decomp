/* HSTMATCH module=hstp_trans_main.prx start=0x0004401c end=0x000446f4 symbol=FUN_0004401c lang=c++ rodata=0x002cbf0c */
/* Reconstruction by an AI agent: port of get_glyph_00043f38.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* gf_string.cpp (per the Sharing twin's assert strings): place of a character in the font texture. A character that
   is not in the texture is drawn into the cell of one that the current frame does not use. Two sorted tables lead to
   the cells: by character code and by use. Returns false when every cell is in use. */
typedef unsigned char u8;
typedef unsigned short u16;

enum { SCE_FONT_NOERROR = 0 };

struct Vec2 {
    float x, y;
};

struct Ref {
    u16 key;
    u16 index;                  /* the cell */
};

struct Less {
    Less() {}
    bool operator()(const Ref &a, const Ref &b) const { return a.key < b.key; }
};

struct Cell {
    u16 code;
    u16 used;                   /* in this frame */
    signed char width, height;
    signed char left, top;
};

struct GlyphInfo {              /* the font library's character record */
    unsigned bitmapWidth;
    unsigned bitmapHeight;
    int bitmapLeft;
    int bitmapTop;
    int unk10[11];
};

struct GlyphImage {             /* the font library's drawing target */
    int pixelFormat;
    int x64, y64;               /* position, 6 fraction bits */
    u16 bufferWidth;
    u16 bufferHeight;
    u16 bytesPerLine;
    u16 pad;
    void *buffer;
};

struct Font {
    char pad0[0x19084];
    void *texture;              /* 0x19084 4 bits per pixel */
    char pad19088[4];
    void *mainFont;             /* 0x1908c */
    void *symbolFont;           /* 0x19090 */
    char pad19094[4];
    int cellWidth;              /* 0x19098 */
    int cellHeight;             /* 0x1909c */
    int m_nCodeTblNum;          /* 0x190a0 */
    Cell *cells;                /* 0x190a4 */
    Ref *m_pCodeRef;            /* 0x190a8 cells by character code */
    Ref *m_pFlagRef;            /* 0x190ac cells by use */
    char pad190b0[4];
    int textureWidth;           /* 0x190b4 */
    int textureHeight;          /* 0x190b8 */

    u16 TakeCell(int index, const u16 &code) { u16 character = code; cells[index].code = character; cells[index].used = 1; return character; }
    void GetCellPos(int index, Vec2 *pos) const
    {
        pos->x = cellWidth * (index % (textureWidth / cellWidth));
        pos->y = cellHeight * (index / (textureWidth / cellWidth));
    }
};

extern "C" {
extern unsigned DAT_003eaae0;                                       /* language */
Ref *FUN_00045260(Ref *first, Ref *last, const u16 *key, Less);     /* lower_bound */
void FUN_000452c8(Ref *first, Ref *last, Less);                     /* sort */
int FUN_002c7878(void *font, u16 code, GlyphInfo *);
int FUN_002c7860(void *font, u16 code, GlyphImage *);
}

extern "C" {
extern const char DAT_00375690[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003756c4[]; /* source file name */
extern const char DAT_00375738[]; /* "index < m_nCodeTblNum" */
extern const char DAT_00375750[]; /* "flag_iter != m_pFlagRef + m_nCodeTblNum" */
extern const char DAT_00375778[]; /* "code_iter != m_pCodeRef + m_nCodeTblNum" */
extern const char DAT_003757a0[]; /* "SCE_FONT_NOERROR == errorCode" */
void FUN_00042c40(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00042c40(DAT_00375690, text, DAT_003756c4, line); for (;;) {} } } while (0)

static inline Ref *FindIndex(Ref *first, Ref *last, int index)
{
    while (first != last && first->index != index)
        ++first;
    return first;
}

extern "C" bool FUN_0004401c(Font *self, u16 code, Vec2 *pos, Vec2 *size, Vec2 *offset)
{
    int index = -1;
    int unused = -1;
    Ref *ref = FUN_00045260(self->m_pCodeRef, self->m_pCodeRef + self->m_nCodeTblNum, &code, Less());
    if (ref != self->m_pCodeRef + self->m_nCodeTblNum && ref->key == code) {
        int index = ref->index;
        HST_ASSERT(index < self->m_nCodeTblNum, DAT_00375738, 1424);
        Cell &cell = self->cells[index];
        cell.used = 1;
        self->GetCellPos(index, pos);
        size->x = cell.width;
        size->y = cell.height;
        offset->x = cell.left;
        offset->y = cell.top;
        return true;
    }

    Ref *code_iter = self->m_pCodeRef;
    if (code_iter->key == 0)
        index = code_iter->index;
    Ref *flag_iter = self->m_pFlagRef;
    if (flag_iter->key == 0) {
        if (flag_iter->index != index) {
            unused = flag_iter->index;
        } else {
            ++flag_iter;
            if (flag_iter->key == 0)
                unused = flag_iter->index;
        }
    }
    if (index >= 0) {
        if (index >= 0) {
            flag_iter = FindIndex(self->m_pFlagRef, self->m_pFlagRef + self->m_nCodeTblNum, index);
            HST_ASSERT(flag_iter != self->m_pFlagRef + self->m_nCodeTblNum, DAT_00375750, 1527);
        }
    } else {
        index = unused;
        if (unused >= 0) {
            code_iter = FindIndex(self->m_pCodeRef, self->m_pCodeRef + self->m_nCodeTblNum, unused);
            HST_ASSERT(code_iter != self->m_pCodeRef + self->m_nCodeTblNum, DAT_00375778, 1536);
        }
    }
    if (index < 0)
        return false;

    u16 symbol = code;
    u16 character = self->TakeCell(index, code);
    self->GetCellPos(index, pos);
    void *font;
    float shift = 0.0f;
    switch (DAT_003eaae0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (symbol == 0x3000 || symbol == 0x266a || (symbol >= 0x300cu && symbol <= 0x300fu) || symbol == 0x2606)
            font = self->symbolFont;
        else
            font = self->mainFont;
        shift = 4.4753084f;
        break;
    default:
        font = self->mainFont;
        break;
    }
    GlyphImage image;
    GlyphInfo info;
    int errorCode = FUN_002c7878(font, character, &info);
    HST_ASSERT(errorCode == SCE_FONT_NOERROR, DAT_003757a0, 1657);
    size->x = info.bitmapWidth;
    size->y = info.bitmapHeight;
    offset->x = info.bitmapLeft;
    offset->y = info.bitmapTop;
    offset->y += shift;
    if (symbol == ' ')
        size->x = 4.0f;
    if (symbol == 0x3000)
        size->x = 8.0f;
    if (symbol == '1')
        size->x = 7.0f;
    self->cells[index].width = (int)size->x;
    self->cells[index].height = (int)size->y;
    self->cells[index].left = (int)offset->x;
    self->cells[index].top = (int)offset->y;
    code_iter->key = character;
    flag_iter->key = 1;
    FUN_000452c8(self->m_pCodeRef, self->m_pCodeRef + self->m_nCodeTblNum, Less());
    FUN_000452c8(self->m_pFlagRef, self->m_pFlagRef + self->m_nCodeTblNum, Less());

    image.pixelFormat = 0;
    image.x64 = (int)(64.0f * pos->x);
    image.y64 = (int)(64.0f * pos->y);
    image.bufferWidth = self->textureWidth;
    image.bufferHeight = self->textureHeight;
    image.bytesPerLine = self->textureWidth / 2;
    image.pad = 0;
    image.buffer = self->texture;
    FUN_002c7860(font, character, &image);
    return true;
}
