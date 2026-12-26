/* HSTMATCH module=hstp_trans_main.prx start=0x0001dc34 end=0x0001de88 symbol=FUN_0001dc34 lang=c++ */
/* Clone of src/eboot/reset_selected_channels_0001dfe8.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct ChannelBits { signed char a:2, b:2, c:2, d:2; };
struct S {
    char pad[128];
    unsigned active, f84;
    ChannelBits channels[6];
};
extern "C" void FUN_0001dc34(S *s, unsigned mask)
{
    s->active &= ~mask;
    if (mask & 0x0001)
        s->channels[0].a = 2;
    if (mask & 0x0002)
        s->channels[0].b = 2;
    if (mask & 0x0004)
        s->channels[0].c = 2;
    if (mask & 0x0008)
        s->channels[0].d = 2;
    if (mask & 0x0010)
        s->channels[1].a = 2;
    if (mask & 0x0020)
        s->channels[1].b = 2;
    if (mask & 0x0040)
        s->channels[1].c = 2;
    if (mask & 0x0080)
        s->channels[1].d = 2;
    if (mask & 0x0400)
        s->channels[2].c = 2;
    if (mask & 0x0800)
        s->channels[2].d = 2;
    if (mask & 0x0100)
        s->channels[2].a = 2;
    if (mask & 0x0200)
        s->channels[2].b = 2;
    if (mask & 0x1000)
        s->channels[3].a = 2;
    if (mask & 0x2000)
        s->channels[3].b = 2;
    if (mask & 0x4000)
        s->channels[3].c = 2;
    if (mask & 0x8000)
        s->channels[3].d = 2;
}
