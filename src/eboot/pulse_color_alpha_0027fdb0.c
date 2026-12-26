/* HSTMATCH module=EBOOT.BIN start=0x0027fdb0 end=0x0027fed8 symbol=FUN_0027fdb0 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, built on the exact sibling 0x0027fcbc (same per-channel clamped pulse) plus the top-byte table write of 0x0027fc70 and the wip near miss fade_color_0027fdb0; exact match verified; names and types await human review. */
#include "hst/color_pulse.h"

extern unsigned char DAT_002caa58[];
extern unsigned int DAT_002fe86c; /* upper limit of the red channel */
extern unsigned int DAT_002fe870; /* upper limit of the green channel */
extern unsigned int DAT_002fe874; /* upper limit of the blue channel */

void FUN_0027fdb0(PulseState *self, unsigned int *out, unsigned int step)
{
    unsigned int packed = self->baseColor;
    *out = packed;
    unsigned int offset = DAT_002caa58[(unsigned int)self->phase % PULSE_TABLE_LEN] / 3;
    unsigned int r, g, b, value;

    value = offset + (packed & 0xff);
    r = DAT_002fe86c;
    r = (r < value) ? r : value;
    value = offset + ((packed >> 8) & 0xff);
    g = DAT_002fe870;
    g = (g < value) ? g : value;
    value = offset + ((packed >> 16) & 0xff);
    b = DAT_002fe874;
    b = (b < value) ? b : value;
    unsigned int color = packed;
    color = (color & 0xffffff00) | (unsigned char)r;
    *out = color;
    color = (color & 0xffff00ff) | ((unsigned char)g << 8);
    *out = color;
    color = (color & 0xff00ffff) | ((unsigned char)b << 16);
    *out = color;
    color = (color & 0x00ffffff) | (DAT_002caa58[(unsigned int)self->phase % PULSE_TABLE_LEN] << 24);
    *out = color;
    self->phase += step & 0xff;
}
