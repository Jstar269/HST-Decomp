/* HSTMATCH module=hstp_trans_main.prx start=0x001a517c end=0x001a54ac symbol=FUN_001a517c lang=c++ */
/* Reconstruction by an AI agent: port of text_layout_line_widths_001987fc.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/text_draw.h"
#include "hst/glyph_style.h"

#define NEWLINE_CODE 10

extern "C" {
extern const char DAT_00388f14[], DAT_00388f90[], DAT_00388f48[], DAT_00388f6c[];
void FUN_001a33a4(const char *, ...);
int FUN_0004495c(TextFont *, unsigned short *, const char *);
int FUN_001a56bc(TextDraw *, unsigned short *);
void FUN_001a4c58(TextDraw *, int *, int *, unsigned short, const char *, GlyphStyle *);
float FUN_000449fc(TextFont *, unsigned short, GlyphStyle *);
}
static inline float GlyphWidth(TextDraw *ctx, const unsigned short &code, GlyphStyle *style)
{
    return FUN_000449fc(ctx->font, code, style);
}

/* Measures the widest line of str (lines end at newline tokens). When out_widths is given, each line's width is stored
   in it, including the last line. A one-byte token that is an escape (codes 7, 8, 11, 12) is measured by its own
   helper; other tokens add the glyph width plus the style's per-glyph spacing. */
extern "C" int FUN_001a517c(TextDraw *ctx, const char *str, const GlyphStyle *style_in, int *out_widths)
{
    int max_width = 0;
    unsigned short tag;
    int current_line_width = 0;
    GlyphStyle style;
    style.scaleX = 1.0f;
    style.scaleY = 1.0f;
    style.unk22 = -32;
    style.x = 0.0f;
    style.y = 0.0f;
    style.w8 = 0;
    style.spacing = 0.0f;
    style.lineGap = 0.0f;
    style.fixedPitch = 0;
    style.unk1e = 0;
    style.unk20 = 0;
    style.unk24 = 16;

    int line_count = 0;
    int adv;

    if (style_in != 0) {
        style = *style_in;
    } else {
        style.scaleX = ctx->cellW;
        style.scaleY = ctx->cellH;
        style.spacing = ctx->spacing;
        style.lineGap = ctx->lineGap;
        style.fixedPitch = (char)ctx->color;
    }

    if (*str != '\0') {
        int *out_ptr = out_widths;
        do {
            adv = FUN_0004495c(ctx->font, &tag, str);
            if (tag == NEWLINE_CODE) {
                if (max_width < current_line_width) {
                    max_width = current_line_width;
                }
                if (out_widths != 0) {
                    if (!(line_count < 10)) {
                        FUN_001a33a4(DAT_00388f14, DAT_00388f90, DAT_00388f48, 1897);
                        for (;;) {}
                    }
                    *out_ptr = current_line_width;
                }
                out_ptr++;
                current_line_width = 0;
                line_count++;
            } else {
                switch (adv) { /* token length in bytes */
                default:
                    FUN_001a33a4(DAT_00388f14, DAT_00388f6c, DAT_00388f48, 1906);
                    for (;;) {}
                case 1:
                    if (FUN_001a56bc(ctx, &tag)) {
                        FUN_001a4c58(ctx, &current_line_width, &adv, tag, str, &style);
                    } else {
                        float w = GlyphWidth(ctx, tag, &style);
                        float t = (float)(int)((float)current_line_width + w);
                        current_line_width = (int)(t + style.spacing);
                    }
                    break;
                case 2:
                case 3:
                    {
                        float w = GlyphWidth(ctx, tag, &style);
                        float t = (float)(int)((float)current_line_width + w);
                        current_line_width = (int)(t + style.spacing);
                    }
                    break;

                }
            }
            str += adv;
        } while (*str != '\0');
    }

    if (tag != NEWLINE_CODE) {
        if (max_width < current_line_width) {
            max_width = current_line_width;
        }
    }

    if (out_widths != 0) {
        if (!(line_count < 10)) {
            FUN_001a33a4(DAT_00388f14, DAT_00388f90, DAT_00388f48, 1940);
            for (;;) {}
        }
        out_widths[line_count] = current_line_width;
    }

    return max_width;
}
