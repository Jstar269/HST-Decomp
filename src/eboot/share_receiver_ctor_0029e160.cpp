/* HSTMATCH module=EBOOT.BIN start=0x0029e160 end=0x0029e3cc symbol=FUN_0029e160 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
#pragma inline_depth(8)
/* Constructor of the scene that receives a shared game: loads its menu file and builds the receiver
   (stream buffer, wireless session, message thread, waiting text). */
#include "hst/adhoc_net.h"
#include "hst/text_bank_lookup.h"
#include "hst/text_draw.h"

enum { STREAM_SIZE = 0x40000, WORK_SIZE = 0x218000, BUFFER_SIZE = 0x10000, TEXT_SIZE = 0x400, NO_LIMIT = 0x7fffffff };

struct Stream { char pad[20]; };
struct Peers { char pad[28]; };
struct Dialog { char pad[44]; };
struct Receiver;
struct Scene {
    void **vtable;
    char pad04[0x3c - 0x04];
    Receiver *receiver;     /* 0x3c */
};
extern "C" {
extern char DAT_002cb9ec[]; /* "ERROR: scesupGameaccInit(): return 0x%08x\n" */
extern char DAT_002cba18[]; /* "NPUG70099" */
extern char DAT_002fe878[]; /* "MTP1A000" */
extern char DAT_002fe888[]; /* "MTP1A001" */
extern char DAT_002fff7c[];
extern char DAT_002fff84[]; /* "menu/game_sharing_recv.xb" */
extern void *DAT_00309e80[];
extern int DAT_0030ebf4;
extern AdhocNet *DAT_00338ac4;
extern TextDraw *DAT_0034176c;
extern int DAT_003415ac;
void *FUN_00000bcc(unsigned size);
void *FUN_00010184(int align, unsigned size);
void FUN_0001cad0(int *loader, int kind, const char *path);
void FUN_0001cb88(int *loader);
void FUN_0001f06c(Scene *self);
void FUN_00047620(int flag);
AdhocNet *FUN_000ba2a8(AdhocNet *self);
void FUN_000ba48c(AdhocNet *self);
void FUN_000ba57c(AdhocNet *self, AdhocConfig *config);
void FUN_000ba9e0(AdhocNet *self, AdhocConfig *config);
Peers *FUN_000c02d8(Peers *self);
void FUN_000fe43c(int flag);
Stream *FUN_000ff4fc(Stream *self, int size);
Dialog *FUN_00111044(Dialog *self, const char *name, int kind);
void FUN_00115088(int bar, int kind, const char *text, int a, int b);
TextBank *FUN_0018c9f4(int bank);
const char *FUN_0018f1ac(TextBank *bank, int group, int index);
char *FUN_00198278(TextDraw *draw, const char *text, int size, char *out);
void FUN_002956e0(Stream *stream);
int FUN_00296b5c(const char *product, int flag);
void FUN_0029e3cc(const char *format, ...);
}
inline Stream *NewStream(int size)
{
    Stream *p = (Stream *)FUN_00000bcc(sizeof(Stream));
    if (p != 0)
        p = FUN_000ff4fc(p, size);
    return p;
}
inline AdhocNet *NewAdhocNet()
{
    AdhocNet *p = (AdhocNet *)FUN_00000bcc(sizeof(AdhocNet));
    if (p != 0)
        p = FUN_000ba2a8(p);
    return p;
}
inline Peers *NewPeers()
{
    Peers *p = (Peers *)FUN_00000bcc(sizeof(Peers));
    if (p != 0)
        p = FUN_000c02d8(p);
    return p;
}
inline Dialog *NewDialog(const char *name, int kind)
{
    Dialog *p = (Dialog *)FUN_00000bcc(sizeof(Dialog));
    if (p != 0)
        p = FUN_00111044(p, name, kind);
    return p;
}

struct Receiver {
    int state;
    Peers *peers;           /* 0x04 */
    void *work;             /* 0x08 */
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    unsigned char unk24;
    unsigned char unk25;
    int peer;               /* 0x28 */
    char pad2c[0x1ac - 0x2c];
    int unk1ac;
    Dialog *dialog;         /* 0x1b0 */
    Stream *stream;         /* 0x1b4 */
    char buffer0[BUFFER_SIZE];
    int filled0;            /* 0x101b8 */
    char buffer1[BUFFER_SIZE];
    int filled1;            /* 0x201bc */
    int unk201c0;
    char text[TEXT_SIZE];   /* 0x201c4 */

};
inline Receiver *InitReceiver(Receiver *self)
{
    self->state = 0;
    self->peers = 0;
    self->work = 0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = NO_LIMIT;
    self->unk18 = NO_LIMIT;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk25 = 0;
    self->peer = -1;
    self->unk1ac = 0;
    self->dialog = 0;
    self->stream = 0;
    self->filled0 = 0;
    self->filled1 = 0;
    self->unk201c0 = 0;
    self->stream = NewStream(STREAM_SIZE);
    FUN_002956e0(self->stream);
    DAT_00338ac4 = NewAdhocNet();
    FUN_000ba48c(DAT_00338ac4);
    AdhocConfig config;
    FUN_000ba9e0(DAT_00338ac4, &config);
    config.poolSize = 0x12000;
    config.unk14 = 0x4000;
    config.product = DAT_002fe878;
    config.groupName = DAT_002fe888;
    FUN_000ba57c(DAT_00338ac4, &config);
    self->peers = NewPeers();
    self->work = FUN_00010184(64, WORK_SIZE);
    self->dialog = NewDialog(DAT_002fff7c, 2);
    const char *message = FUN_00198278(DAT_0034176c, FUN_0018f1ac(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_ADHOC, 1), TEXT_SIZE, self->text);
    FUN_00115088(DAT_003415ac, 3, message, 0, 0);
    FUN_000fe43c(1);
    int error = FUN_00296b5c(DAT_002cba18, 0);
    if (error < 0)
        FUN_0029e3cc(DAT_002cb9ec, error);
    return self;
}

extern "C" Scene *FUN_0029e160(Scene *self)
{
    FUN_0001f06c(self);
    self->vtable = DAT_00309e80;
    self->receiver = 0;
    FUN_0001cad0(&DAT_0030ebf4, 1, DAT_002fff84);
    Receiver *receiver = (Receiver *)FUN_00000bcc(sizeof(Receiver));
    if (receiver != 0)
        receiver = InitReceiver(receiver);
    self->receiver = receiver;
    FUN_0001cb88(&DAT_0030ebf4);
    FUN_00047620(0);
    return self;
}
