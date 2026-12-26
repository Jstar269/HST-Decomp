/* HSTMATCH module=EBOOT.BIN start=0x00044550 end=0x000447b8 symbol=FUN_00044550 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Draws one letter of a text line: fits it into the fixed width when there is one, sets the clip rectangle, draws
   it and moves the pen on. */
#pragma inline_depth(8)
struct Vec2 {
    float x, y;
    Vec2() {}
};
struct Style {
    float x;             /* 0x00: moves on with each letter */
    float y;             /* 0x04 */
    unsigned short depth; /* 0x08 */
    float scale_x;       /* 0x0c */
    float scale_y;       /* 0x10 */
    float spacing;       /* 0x14 */
    int colour;          /* 0x18 */
    signed char pitch;   /* 0x1c: fixed width of a letter, zero for proportional text */
    short left;          /* 0x1e */
    short top;           /* 0x20 */
    short right;         /* 0x22 */
    short bottom;        /* 0x24 */
};
struct DrawList;
union Colour {
    unsigned abgr;
    unsigned char part[4];
};
struct TextQueue {
    char pad0[0x19074];
    DrawList *list; /* 0x19074 */
};
extern "C" {
bool FUN_00043f38(TextQueue *self, unsigned short letter, Vec2 *texture, Vec2 *size, Vec2 *offset);
bool FUN_00044c3c(TextQueue *self, unsigned short letter); /* is it half width */
void FUN_00051478(DrawList *list, unsigned command);
void FUN_000524a8(DrawList *list, Colour colour, float u0, float v0, float x0, float y0, float u1, float v1, float x1, float y1,
                  float z);
}

extern "C" void FUN_00044550(TextQueue *self, Style *style, unsigned short letter, Colour colour)
{
    float y, advance, pitch, height, width, x;
    if (FUN_00044c3c(self, letter))
        pitch = (float)style->pitch / 2.0f;
    else
        pitch = (float)style->pitch;
    Vec2 texture, size, offset;
    if (FUN_00043f38(self, letter, &texture, &size, &offset)) {
        offset.y -= 14.5f;
        offset.y *= style->scale_y;
        offset.x *= style->scale_y;
        advance = size.x * style->scale_x;
        height = size.y * style->scale_y;
        width = advance;
        int fit = 0;
        if (pitch) {
            if (advance < pitch)
                fit = 1;
            if (advance > pitch)
                fit = 2;
        }
        switch (fit) {
        default:
            offset.x = 0.0f;
            break;
        case 1:
            offset.x = -(pitch - advance) / 2.0f;
            advance = pitch;
            break;
        case 2:
            offset.x = 0.0f;
            width = pitch;
            advance = pitch;
            break;
        }
        x = style->x - offset.x;
        y = style->y - offset.y;
        FUN_00051478(self->list, 0xd4000000u | style->top << 10 | style->left);
        FUN_00051478(self->list, 0xd5000000u | style->bottom << 10 | style->right);
        FUN_000524a8(self->list, colour, texture.x, texture.y, x, y, texture.x + size.x, texture.y + size.y, x + width, y + height,
                     (float)style->depth);
        style->x += advance + style->spacing;
    }
}
