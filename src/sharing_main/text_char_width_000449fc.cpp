/* HSTMATCH module=hstp_trans_main.prx start=0x000449fc end=0x00044ab0 symbol=FUN_000449fc lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): used the shared font and glyph style for full and half fixed pitch; exact match verified; names and types await human review. */
/* gf_string.cpp (the callee's assert names the file): width of one character code. FUN_0004401c
   looks the code up and fills three float pairs (named as in text_layout_height_00044c88.cpp); with a
   fixed pitch set (signed byte at +0x1c) the width is that pitch, halved when FUN_00044de0 classes
   the code as half-width (high byte 0, or 0xff with a low byte in 0x60..0x9f); otherwise it is the
   looked-up width scaled by the float at +0xc. Both callees read the code as an unsigned short. */
#include "hst/glyph_style.h"
#include "hst/text_draw.h"

extern "C" {
int FUN_0004401c(TextFont *ctx, unsigned short code, float *box, float *size, float *align);
int FUN_00044de0(TextFont *ctx, unsigned short code);
}

static inline float FixedPitchWidth(TextFont *ctx, unsigned short code, GlyphStyle *style)
{
  if (FUN_00044de0(ctx, code) != 0) {
    return (float)style->fixedPitch / 2.0f;
  }
  return (float)style->fixedPitch;
}

extern "C" float FUN_000449fc(TextFont *ctx, unsigned short code, GlyphStyle *style)
{
  float w = 0.0f;
  float box[2];
  float size[2];
  float align[2];

  if (FUN_0004401c(ctx, code, box, size, align) != 0) {
    if (style->fixedPitch != 0) {
      w = FixedPitchWidth(ctx, code, style);
    } else {
      w = size[0] * style->scaleX;
    }
  }
  return w;
}
