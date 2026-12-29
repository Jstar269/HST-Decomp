/* HSTMATCH module=hstp_trans_main.prx start=0x00044c88 end=0x00044de0 symbol=FUN_00044c88 lang=c++ */
/* Clone of src/eboot/text_layout_height_00044ae4.cpp (hstclone.py tag ag56c): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with GlyphStyle and TextFont; the height of one character in a function that takes it by const reference; exact match verified; names and types await human review. */
#include "hst/glyph_style.h"
#include "hst/text_draw.h"

extern "C" {
int FUN_0004495c(TextFont *ctx, unsigned short *tag, const char *str);
int FUN_0004401c(TextFont *ctx, unsigned short code, float *box, float *size, float *align);
}

/* Height of the line that one character needs. */
static inline float CharHeight(TextFont *ctx, const unsigned short &code, GlyphStyle *style)
{
    float extra = 0.0f;
    float box[2];
    float size[2];
    float align[2];

    if (FUN_0004401c(ctx, code, box, size, align)) {
        if (style->fixedPitch != 0)
            extra = (float)style->fixedPitch;
        else
            extra = size[1] * style->scaleY;
    }
    return style->lineGap + extra;
}

extern "C" float FUN_00044c88(TextFont *ctx, const char *str, GlyphStyle *style)
{
    float line_height = 16.0f;
    float total_height = 0.0f;
    int adv;
    unsigned short tag;

    while (*str != '\0') {
        adv = FUN_0004495c(ctx, &tag, str);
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
