/* HSTMATCH module=hstp_trans_main.prx start=0x000521a4 end=0x000522c0 symbol=FUN_000521a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Emits the GE texture state commands (flush, base pointer, buffer width 512, 512x512 size, mode, pixel format, mapping, wrap, filter, function, enable) into the renderer command list. */
struct Renderer {
    char pad00[0x28];
    unsigned *list; /* 0x28 */
    void Put(unsigned cmd, unsigned arg) { *list = (cmd << 24) | arg; list++; }
};

extern "C" {
extern unsigned DAT_003d458c;

void FUN_000521a4(Renderer *self, unsigned texAddr)
{
    self->Put(0xcb, 0);
    self->Put(0xa0, texAddr & 0x00ffffffu);
    self->Put(0xa8, (((texAddr >> 24) & 0xffu) << 16) | 0x200u);
    self->Put(0xb8, 0x0909u);
    self->Put(0xc2, 0);
    self->Put(0xc3, DAT_003d458c);
    self->Put(0xc0, 0);
    self->Put(0xc7, 0x0101u);
    self->Put(0xc6, 0x0101u);
    self->Put(0xc9, 0x010000u);
    self->Put(0x1e, 1);
}
}
