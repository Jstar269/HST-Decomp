/* HSTMATCH module=hstp_trans_main.prx start=0x001a4c58 end=0x001a517c symbol=FUN_001a4c58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the array of callbacks is taken into a local in place of a byte offset; exact match verified; names and types await human review. */
/* Width of one text escape tag (codes 7, 8, 11, 12) for the line-width pass: the tag either just advances the cursor or
   expands to a string from one of the context callbacks, whose glyph widths (plus the style's per-glyph spacing) are
   added to *width. */
#include "hst/text_draw.h"
#include "hst/glyph_style.h"

/* Escape codes handled by the tag width pass (names after the layout pass that draws them). */
enum { TAG_COLOR = 7, TAG_STRING = 8, TAG_ICON = 11, TAG_SIZE = 12 };

#define ICON_WIDTH 20 /* width added for an inline icon */

extern "C" int FUN_0004495c(TextFont *, unsigned short *, const char *);
extern "C" float FUN_000449fc(TextFont *, unsigned short, GlyphStyle *);
extern "C" int FUN_00014a40(const char *);
extern "C" const char *FUN_001a573c(TextDraw *, int);

static inline void AddTextWidth(TextDraw *ctx, int *width, const char *s, GlyphStyle *style)
{
    int len = FUN_00014a40(s);
    int i = 0;
    while (i < len) {
        unsigned short ch;
        int n = FUN_0004495c(ctx->font, &ch, s + i);
        float w = FUN_000449fc(ctx->font, ch, style);
        i += n;
        *width = (int)((float)*width + w);
        *width = (int)((float)*width + style->spacing);
    }
}

extern "C" void FUN_001a4c58(TextDraw *ctx, int *width, int *adv, unsigned short tag, const char *str, GlyphStyle *style)
{
    switch (tag) {
    case TAG_COLOR:
        *adv += 1;
        break;
    case TAG_STRING:
        *adv += 2;
        if (ctx->fn80 != 0) {
            unsigned short lo = (unsigned char)str[2] - 0x10;
            unsigned short hi = (unsigned short)str[1] & 0xffbf;
            AddTextWidth(ctx, width, ctx->fn8(lo + hi * 0xf0), style);
        }
        break;
    case TAG_SIZE: {
        *adv += 1;
        int c = (unsigned char)str[1];
        if (c >= 0xd0) {
            if (ctx->fnD0 != 0)
                AddTextWidth(ctx, width, ctx->fnD0(c), style);
        } else if (c >= 0xc0) {
            if (ctx->fnC0 != 0)
                AddTextWidth(ctx, width, ctx->fnC0(c - 0xc0), style);
        } else if (c >= 0x80) {
            if (ctx->fn80 != 0)
                AddTextWidth(ctx, width, ctx->fn80(c - 0x80), style);
        }
        break;
    }
    case TAG_ICON: {
        *adv += 1;
        int c = (unsigned char)str[1];
        if (c >= 0x40 && c < 0x4e) {
            *width += ICON_WIDTH;
            *width = (int)((float)*width + style->spacing);
        } else if (c >= 0x60 && c < 0x63) {
            TextStrFn *vars = ctx->vars;
            TextStrFn *fp = &vars[c - 0x60];
            if (*fp != 0 && (*fp)() != 0)
                AddTextWidth(ctx, width, (*fp)(), style);
        } else if (c >= 0x80 && c < 0x84) {
            AddTextWidth(ctx, width, FUN_001a573c(ctx, c - 0x80), style);
        }
        break;
    }
    }
}
