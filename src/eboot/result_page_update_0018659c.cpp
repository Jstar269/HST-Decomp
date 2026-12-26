/* HSTMATCH module=EBOOT.BIN start=0x0018659c end=0x00186a2c symbol=FUN_0018659c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Redraws the result page: four stat frames (the last one only in game mode 5), four stat icons that light up when
   their bonus was earned, and the four captions with the numbers of the finished round. */
struct Icon {
    char pad00[0x24];
    int frame;              /* 0x24 */
    int baseFrame;          /* 0x28 */
    void SetFrames(int value)
    {
        frame = value;
        baseFrame = value;
    }
};

struct IconItem {
    Icon *icon;
    int frame;              /* 0x04 */
    char pad08[0xc];
};

struct TextWidget;
extern "C" void FUN_0010d4a8(TextWidget *text);

struct TextWidget {
    virtual void slot0();
    virtual void Hide(int hidden);
    virtual void slot2();
    virtual void slot3();
    virtual void SetColor(unsigned color);
    char pad004[0xf8 - 4];
    const char *str;        /* 0xf8 */
    char pad0fc[0x138 - 0xfc];
    int fromTable;          /* 0x138 */
    void Set(const char *s, int table)
    {
        str = s;
        fromTable = table;
        FUN_0010d4a8(this);
    }
};

struct Label {
    TextWidget *text;
    int unk04;
    int unk08;
};

struct RoundResult {
    unsigned short item;    /* 0x00 */
    unsigned short unk02;
    unsigned short unk04;
    unsigned short unk06;
    unsigned char itemNew;  /* 0x08 */
    unsigned char unk09;
    unsigned char unk0a;
};

struct Game {
    char pad000[0x59e];
    RoundResult result;     /* 0x59e */
    char pad5aa[0x5bc - 0x5aa];
    int mode;               /* 0x5bc */
};

struct Element {
    char pad00[0x64];
    signed char kind : 4;   /* 0x64 */
};

struct ResultPage {
    char pad0000[0x1f88];
    IconItem stats[4];      /* 0x1f88 */
    IconItem frames[4];     /* 0x1fd8 */
    char pad2028[0x27d4 - 0x2028];
    Label captions[4];      /* 0x27d4 */
};

extern "C" {
extern void *DAT_00338b08;
Game *FUN_0016bc70(void);
Element *FUN_000d8c24(void *table, int group, int index);
void FUN_000ffb3c(Icon *icon, int hidden);
const char *FUN_001fea10(int group, int table, int index);
}

extern "C" void FUN_0018659c(ResultPage *self)
{
    RoundResult *result = &FUN_0016bc70()->result;
    FUN_0016bc70();         /* result not used */
    {
        IconItem *a = &self->frames[0];
        IconItem *b = &self->frames[1];
        IconItem *c = &self->frames[2];
        IconItem *d = &self->frames[3];
        if (FUN_0016bc70()->mode == 5) {
            FUN_000ffb3c(a->icon, 0);
            FUN_000ffb3c(b->icon, 0);
            FUN_000ffb3c(c->icon, 0);
            FUN_000ffb3c(d->icon, 0);
            a->icon->SetFrames(a->frame);
            b->icon->SetFrames(a->frame + 1);
            c->icon->SetFrames(a->frame + 2);
            d->icon->SetFrames(a->frame + 3);
        } else {
            FUN_000ffb3c(a->icon, 0);
            FUN_000ffb3c(b->icon, 0);
            FUN_000ffb3c(c->icon, 0);
            FUN_000ffb3c(d->icon, 1);
            a->icon->SetFrames(a->frame);
            b->icon->SetFrames(a->frame + 1);
            c->icon->SetFrames(a->frame + 4);
        }
    }
    {
        IconItem *a = &self->stats[0];
        IconItem *b = &self->stats[1];
        IconItem *c = &self->stats[2];
        IconItem *d = &self->stats[3];
        int unk04 = result->unk04;
        int unk06 = result->unk06;
        Element *element = FUN_000d8c24(DAT_00338b08, 1, result->item);
        if (result->itemNew && element != 0 && element->kind == 1) {
            FUN_000ffb3c(a->icon, 0);
            a->icon->SetFrames(a->frame + 1);
        } else {
            FUN_000ffb3c(a->icon, 1);
        }
        FUN_000ffb3c(b->icon, 1);
        if (result->unk09 && unk04 != 0)
            FUN_000ffb3c(c->icon, 0);
        else
            FUN_000ffb3c(c->icon, 1);
        if (FUN_0016bc70()->mode == 5) {
            if (result->unk0a && unk06 != 0)
                FUN_000ffb3c(d->icon, 0);
            else
                FUN_000ffb3c(d->icon, 1);
        } else {
            FUN_000ffb3c(d->icon, 1);
        }
    }
    {
        TextWidget *a = self->captions[0].text;
        TextWidget *b = self->captions[1].text;
        TextWidget *c = self->captions[2].text;
        TextWidget *d = self->captions[3].text;
        RoundResult *r = &FUN_0016bc70()->result;
        if (FUN_0016bc70()->mode == 5) {
            a->Hide(0);
            b->Hide(0);
            c->Hide(0);
            d->Hide(0);
            a->Set(FUN_001fea10(3, 0, r->item), 0);
            b->Set(FUN_001fea10(1, 0, r->unk02), 0);
            c->Set(FUN_001fea10(0, 0, r->unk04), 0);
            d->Set(FUN_001fea10(0, 0, r->unk06), 0);
        } else {
            a->Hide(0);
            b->Hide(0);
            c->Hide(0);
            d->Hide(1);
            a->Set(FUN_001fea10(3, 0, r->item), 0);
            b->Set(FUN_001fea10(1, 0, r->unk02), 0);
            c->Set(FUN_001fea10(0, 0, r->unk04), 0);
        }
        a->SetColor(0x80000000);
        b->SetColor(0x80000000);
        c->SetColor(0x80000000);
        d->SetColor(0x80000000);
    }
}
