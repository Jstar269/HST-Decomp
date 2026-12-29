/* HSTMATCH module=hstp_trans_main.prx start=0x00043530 end=0x00043664 symbol=FUN_00043530 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): GlyphStyle of hst/glyph_style.h, whose members the game sets again when no style is given, in the constructor's order; exact match verified; names and types await human review. */
/* Measures a text with a style, or with the plain one when there is none: its width and its height. */
#include "hst/glyph_style.h"

struct TextFont;

extern "C" float FUN_00044b18(TextFont *, const char *text, GlyphStyle *);
extern "C" float FUN_00044c88(TextFont *, const char *text, GlyphStyle *);

/* Fills a style with the default values. */
static inline void SetDefaults(GlyphStyle &style)
{
    style.x = 0.0f;
    style.y = 0.0f;
    style.w8 = 0;
    style.scaleX = 1.0f;
    style.scaleY = 1.0f;
    style.spacing = 0.0f;
    style.lineGap = 0.0f;
    style.fixedPitch = 0;
    style.unk1e = 0;
    style.unk20 = 0;
    style.unk22 = -32;
    style.unk24 = 16;
}

extern "C" void FUN_00043530(TextFont *font, const char *text, float *width, float *height, const GlyphStyle *given)
{
    GlyphStyle style;
    SetDefaults(style);
    if (given != 0) {
        style = *given;
    } else {
        style.x = 0.0f;
        style.y = 0.0f;
        style.scaleX = 1.0f;
        style.scaleY = 1.0f;
        style.spacing = 0.0f;
        style.lineGap = 0.0f;
        style.fixedPitch = 0;
    }
    *width = FUN_00044b18(font, text, &style);
    *height = FUN_00044c88(font, text, &style);
}
