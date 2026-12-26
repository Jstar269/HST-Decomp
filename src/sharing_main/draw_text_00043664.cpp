/* HSTMATCH module=hstp_trans_main.prx start=0x00043664 end=0x00043d70 symbol=FUN_00043664 lang=c++ */
/* Reconstruction by an AI agent: port of draw_text_00043580.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Put a text into the draw queue that flush_text_queue_00043ca0.cpp empties, one entry per line. Centred text gets
   every line centred on its own (or at a mark, <9>X) and may hold control codes: <9>C0 colour, <9>Y<digit> moves
   down, <11><code> inserts a name from the game. Returns the width of the text. */
struct Style {
    float x, y;
    unsigned short unk8;
    float scaleX, scaleY;
    float spaceX, spaceY;
    signed char fixedWidth;
    short unk1e, unk20, unk22, unk24;

    Style()
        : x(0.0f), y(0.0f), unk8(0), scaleX(1.0f), scaleY(1.0f), spaceX(0.0f), spaceY(0.0f), fixedWidth(0), unk1e(0),
          unk20(0), unk22(-32), unk24(16) {}
    void SetPos(float newX, float newY) { x = newX; y = newY; }
    void SetScale(float newX, float newY) { scaleX = newX; scaleY = newY; }
    void SetSpace(float newX, float newY) { spaceX = newX; spaceY = newY; }
};

struct Color {
    unsigned char r, g, b, a;

    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
    operator unsigned() const { return *(const unsigned *)this; }
};

struct Line {
    Style style;
    const unsigned short *text;     /* 0x28 */
    unsigned color;                 /* 0x2c */
};

enum { TEXT_MAX = 2048, LINE_MAX = 2048 };

struct Font {
    char pad0[0x40];
    Style style;                    /* 0x00040 */
    unsigned color;                 /* 0x00068 */
    unsigned short text[TEXT_MAX];  /* 0x0006c */
    unsigned short *cursor;         /* 0x0106c */
    Line lines[LINE_MAX];           /* 0x01070 */
    Line *end;                      /* 0x19070 */
    char pad19074[0x1909c - 0x19074];
    int lineHeight;                 /* 0x1909c */
};

struct NameSource {
    char pad0[0x8c];
    const char *(*getName[3])();    /* 0x8c */
};

enum { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };
enum { CODE_CONTROL = 9, CODE_NEWLINE = 10, CODE_NAME = 11 };

extern "C" {
extern NameSource *DAT_003eaaac;
extern const char DAT_00375724[];                                   /* "IllegalCode, %d\n" */
float FUN_00044b18(Font *, const char *, const Style *);            /* width of a text */
float FUN_00044c88(Font *, const char *, const Style *);            /* height of a text */
float FUN_00043264(Font *, const char *);                           /* the same without centring and codes */
int FUN_0004495c(Font *, unsigned short *code, const char *);       /* next character, returns its bytes */
float FUN_000449fc(Font *, unsigned short code, const Style *);     /* width of a character */
void FUN_00042c40(const char *, ...);                               /* printf */
unsigned FUN_00014a40(const char *);                                /* strlen */
}

static inline void CenterLine(Line *line, float width, float lineWidth, float mark)
{
    if (mark < 0.0f)
        line->style.x += (width - lineWidth) / 2.0f;
    else
        line->style.x += width / 2.0f - mark;
}

extern "C" float FUN_00043664(Font *self, const char *text, const Style *init, int align)
{
    Style style;
    if (init != 0) {
        style = *init;
    } else {
        style.SetPos(0.0f, 0.0f);
        style.SetScale(1.0f, 1.0f);
        style.SetSpace(0.0f, 0.0f);
        style.fixedWidth = 0;
    }
    self->style.SetSpace(style.spaceX, style.spaceY);
    self->style.fixedWidth = style.fixedWidth;
    float width = FUN_00044b18(self, text, &style);
    float height = FUN_00044c88(self, text, &style);
    switch (align) {
    case ALIGN_LEFT:
        break;
    case ALIGN_CENTER:
        style.x -= width / 2.0f;
        style.y -= height / 2.0f;
        break;
    case ALIGN_RIGHT:
        style.x -= width;
        style.y -= height;
        break;
    }
    self->style.SetPos(style.x, style.y);
    self->style.SetScale(style.scaleX, style.scaleY);
    self->style.unk8 = style.unk8;
    if (align != ALIGN_CENTER)
        return FUN_00043264(self, text);

    float lineWidth;
    float mark = -1.0f;
    while (*text != 0) {
        if (self->cursor == self->text + TEXT_MAX)
            return 0.0f;
        Line *line = self->end;
        if (line == self->lines + LINE_MAX)
            return 0.0f;
        line->style = self->style;
        self->end->color = self->color;
        self->end->text = self->cursor;
        self->end = self->end + 1;
        lineWidth = 0.0f;
        while (*text != 0) {
            if (self->cursor == self->text + TEXT_MAX - 1)
                break;
            unsigned short code;
            int size = FUN_0004495c(self, &code, text);
            switch (code) {
            default:
                *self->cursor++ = code;
                lineWidth += FUN_000449fc(self, code, &self->style);
                break;
            case CODE_CONTROL:
                if (text[1] == 'C') {
                    text++;
                    if (text[1] == '0') {
                        line->color = Color(128, 0, 128, 128);
                        text++;
                    }
                } else if (text[1] == 'Y') {
                    line->style.y += text[2] - '0';
                    self->style.y += text[2] - '0';
                    text += 2;
                } else if (text[1] == 'X') {
                    text++;
                    mark = lineWidth;
                }
                break;
            case CODE_NAME: {
                text++;
                int name = *(const unsigned char *)text;
                if (name >= 64 && name < 78) {
                    FUN_00042c40(DAT_00375724, name);
                } else if (name >= 96 && name < 99) {
                    int index = name - 96;
                    if (DAT_003eaaac->getName[index] != 0 && DAT_003eaaac->getName[index]() != 0) {
                        const char *string = DAT_003eaaac->getName[index]();
                        unsigned short character = 0;
                        unsigned pos = 0;
                        while (pos < FUN_00014a40(string)) {
                            int length = FUN_0004495c(self, &character, string + pos);
                            lineWidth += FUN_000449fc(self, character, &self->style);
                            *self->cursor++ = character;
                            pos += length;
                        }
                    }
                } else if (name != 0) {
                    FUN_00042c40(DAT_00375724, name);
                }
                break;
            }
            case 0:
                break;
            case CODE_NEWLINE:
                self->style.y += self->style.spaceY + self->style.scaleY * self->lineHeight;
                CenterLine(line, width, lineWidth, mark);
                line = self->end;
                mark = -1.0f;
                lineWidth = 0.0f;
                line->style = self->style;
                self->end->color = self->color;
                *self->cursor++ = 0;
                self->end->text = self->cursor;
                self->end = self->end + 1;
                if (self->end == self->lines + LINE_MAX)
                    return 0.0f;
                break;
            }
            text += size;
        }
        *self->cursor++ = 0;
        CenterLine(line, width, lineWidth, mark);
    }
    return width;
}
