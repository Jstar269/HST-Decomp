/* HSTMATCH module=hstp_trans_main.prx start=0x000459d0 end=0x00045af8 symbol=FUN_000459d0 lang=c++ */
/* Clone of src/eboot/encode_utf8_000458d0.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct in_tag {};
struct fwd_tag : in_tag {};
struct Str { unsigned flags, size; char *data; };
union Wide {
    struct { unsigned flags, size; const unsigned short *data; } heap;
    struct { unsigned short flags, text[5]; } small;
};
struct Text { Str bytes; Wide wide; };
extern "C" void FUN_00003370(Str *, unsigned, unsigned, const char *, const char *, fwd_tag);
extern "C" void FUN_00003ed4(Str *, unsigned);
extern "C" void FUN_00045bc8(Str *, const char *);

extern "C" void FUN_000459d0(Text *self)
{
    const unsigned short *p = self->wide.heap.flags & 1 ?
        self->wide.heap.data : self->wide.small.text;
    FUN_00003370(&self->bytes, 0, -1, 0, 0, fwd_tag());
    FUN_00003ed4(&self->bytes, 256);
    for (; *p; ++p) {
        char buf[4];
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        int c = *p;
        if (c < 128)
            buf[0] = c & 127;
        if (128 <= c && c < 2048) {
            buf[0] = 192 + ((c >> 6) & 31);
            buf[1] = 128 + (c & 63);
        }
        if (2048 <= c && c < 65536) {
            buf[0] = 224 + ((c >> 12) & 15);
            buf[1] = 128 + ((c >> 6) & 63);
            buf[2] = 128 + (c & 63);
        }
        FUN_00045bc8(&self->bytes, buf);
    }
}
