/* HSTMATCH module=hstp_trans_main.prx start=0x00231a6c end=0x00231c28 symbol=FUN_00231a6c lang=c++ */
/* Clone of src/eboot/draw_sprite_list_002224f8.cpp (hstclone.py tag c21sn6s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the sprites are an array in the object, walked by index; exact match verified; names and types await human review. */
struct Tag4 { unsigned char c[4]; };

struct Tex {
    char pad[8];
    int w;
    int h;
};

struct Sprite {
    unsigned char enabled;
    char pad01[3];
    Tex *tex;
    char pad08[4];
    float alpha;
    float scale;
    char pad14[4];
    int cx;
    int cy;
    char pad20[0x10];
};              /* size 0x30 */

struct SpriteList {
    char pad00[0x20];
    Sprite item[16];
};

extern "C" void FUN_00051e30(void *p, int a, int b, int c, int d, int e, int f);
extern "C" void FUN_00052354(void *p, Tag4 t, float a, float b, float c, float d,
                             float e, float f, float g, float h, float i);
extern "C" void FUN_000522c0(void *p);

/* Draws the textures of the sprites that are on, scaled round their centres and faded by their alpha. */
extern "C" void FUN_00231a6c(SpriteList *self)
{
    for (int i = 0; i < 16; i++) {
        if (self->item[i].enabled != 0 && self->item[i].alpha > 0.0f) {
            Tag4 tag;
            tag.c[0] = 0x80;
            tag.c[1] = 0x80;
            tag.c[2] = 0x80;
            float a = self->item[i].alpha * 128.0f;
            Tex *t = self->item[i].tex;
            tag.c[3] = (unsigned int)a;
            int w = t->w;
            int cx = self->item[i].cx;
            int h = t->h;
            int cy = self->item[i].cy;
            float fw = (float)w * self->item[i].scale;
            int x0 = (int)((float)cx - fw / 2.0f);
            float fh = (float)h * self->item[i].scale;
            int y0 = (int)((float)cy - fh / 2.0f);
            FUN_00051e30(t, 0, 0, 480, 272, 0, 0);
            FUN_00052354(t, tag, 0.0f, 0.0f, (float)x0, (float)y0, (float)w, (float)h, (float)x0 + fw, (float)y0 + fh, 65535.0f);
            FUN_000522c0(t);
        }
    }
}
