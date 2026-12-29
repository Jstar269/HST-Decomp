/* HSTMATCH module=EBOOT.BIN start=0x00044ae4 end=0x00044c3c symbol=FUN_00044ae4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with GlyphStyle and TextFont; the height of one character in a function that takes it by const reference; exact match verified; names and types await human review. */
#include "hst/glyph_style.h"
#include "hst/text_draw.h"

extern "C" {
int FUN_000447b8(TextFont *ctx, unsigned short *tag, const char *str);
int FUN_00043f38(TextFont *ctx, unsigned short code, float *box, float *size, float *align);
}

/* Height of the line that one character needs. */
static inline float CharHeight(TextFont *ctx, const unsigned short &code, GlyphStyle *style)
{
    float extra = 0.0f;
    float box[2];
    float size[2];
    float align[2];

    if (FUN_00043f38(ctx, code, box, size, align)) {
        if (style->fixedPitch != 0)
            extra = (float)style->fixedPitch;
        else
            extra = size[1] * style->scaleY;
    }
    return style->lineGap + extra;
}

extern "C" float FUN_00044ae4(TextFont *ctx, const char *str, GlyphStyle *style)
{
    float line_height = 16.0f;
    float total_height = 0.0f;
    int adv;
    unsigned short tag;

    while (*str != '\0') {
        adv = FUN_000447b8(ctx, &tag, str);
        if (tag == 9 && str[1] == 'Y') {
            total_height += (float)(str[2] - '0');
            str += 2;
        } else if (tag == 10) {
            total_height += line_height;
            line_height = 0.0f;
        } else {
            float h = CharHeight(ctx, tag, style);
            if (line_height < h) {
                line_height = h;
            }
        }
        str += adv;
    }

    if (tag != 10) {
        total_height += line_height;
    }
    return total_height;
}
