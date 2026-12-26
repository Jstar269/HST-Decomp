/* HSTMATCH module=hstp_trans_main.prx start=0x00291224 end=0x0029134c symbol=FUN_00291224 lang=c99 */
/* Clone of src/eboot/pulse_color_alpha_0027fdb0.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, built on the exact sibling 0x0027fcbc (same per-channel clamped pulse) plus the top-byte table write of 0x0027fc70 and the wip near miss fade_color_00291224; exact match verified; names and types await human review. */
#include "hst/color_pulse.h"

extern unsigned char DAT_002db018[];
extern unsigned int DAT_003a76cc; /* upper limit of the red channel */
extern unsigned int DAT_003a76d0; /* upper limit of the green channel */
extern unsigned int DAT_003a76d4; /* upper limit of the blue channel */

void FUN_00291224(PulseState *self, unsigned int *out, unsigned int step)
{
    unsigned int packed = self->baseColor;
    *out = packed;
    unsigned int offset = DAT_002db018[(unsigned int)self->phase % PULSE_TABLE_LEN] / 3;
    unsigned int r, g, b, value;

    value = offset + (packed & 0xff);
    r = DAT_003a76cc;
    r = (r < value) ? r : value;
    value = offset + ((packed >> 8) & 0xff);
    g = DAT_003a76d0;
    g = (g < value) ? g : value;
    value = offset + ((packed >> 16) & 0xff);
    b = DAT_003a76d4;
    b = (b < value) ? b : value;
    unsigned int color = packed;
    color = (color & 0xffffff00) | (unsigned char)r;
    *out = color;
    color = (color & 0xffff00ff) | ((unsigned char)g << 8);
    *out = color;
    color = (color & 0xff00ffff) | ((unsigned char)b << 16);
    *out = color;
    color = (color & 0x00ffffff) | (DAT_002db018[(unsigned int)self->phase % PULSE_TABLE_LEN] << 24);
    *out = color;
    self->phase += step & 0xff;
}
