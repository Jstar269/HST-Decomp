/* HSTMATCH module=EBOOT.BIN start=0x00044858 end=0x0004490c symbol=FUN_00044858 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): used the shared font and glyph style for full and half fixed pitch; exact match verified; names and types await human review. */
/* gf_string.cpp (the assert in the Sharing twin's callee names the file): width of one character
   code. FUN_00043f38 looks the code up and fills three float pairs (named as in
   text_layout_height_00044ae4.cpp); with a fixed pitch set (signed byte at +0x1c) the width is that
   pitch, halved when FUN_00044c3c classes the code as half-width (high byte 0, or 0xff with a low
   byte in 0x60..0x9f); otherwise it is the looked-up width scaled by the float at +0xc. Both
   callees read the code as an unsigned short. */
#include "hst/glyph_style.h"
#include "hst/text_draw.h"

extern "C" {
int FUN_00043f38(TextFont *ctx, unsigned short code, float *box, float *size, float *align);
int FUN_00044c3c(TextFont *ctx, unsigned short code);
}

static inline float FixedPitchWidth(TextFont *ctx, unsigned short code, GlyphStyle *style)
{
  if (FUN_00044c3c(ctx, code) != 0) {
    return (float)style->fixedPitch / 2.0f;
  }
  return (float)style->fixedPitch;
}

extern "C" float FUN_00044858(TextFont *ctx, unsigned short code, GlyphStyle *style)
{
  float w = 0.0f;
  float box[2];
  float size[2];
  float align[2];

  if (FUN_00043f38(ctx, code, box, size, align) != 0) {
    if (style->fixedPitch != 0) {
      w = FixedPitchWidth(ctx, code, style);
    } else {
      w = size[0] * style->scaleX;
    }
  }
  return w;
}
