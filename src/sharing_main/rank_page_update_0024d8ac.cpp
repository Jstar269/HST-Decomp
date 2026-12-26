/* HSTMATCH module=hstp_trans_main.prx start=0x0024d8ac end=0x0024dc50 symbol=FUN_0024d8ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/rows_update_retry_0023d714.cpp); exact match verified; names and types await human review. */
/* Refresh the rank page: every rank up to the best one reached by a character gets its name and its frame, the others
   are hidden. */
struct Widget {
    char pad00[0x24];
    int frame;                /* 0x24 */
    int nextFrame;            /* 0x28 */
    void SetFrame(int n) { frame = n; nextFrame = n; }
};

struct Slot {
    Widget *widget;           /* 0x00 */
    int base;                 /* 0x04 */
    int unk08[3];
};

struct SettingsEntry {
    int unk00;
    float points;             /* 0x04 */
};

struct Thresholds;

struct Page {
    char pad00[0x2c];
    Slot slots[130];          /* 0x2c */
};

enum { kRanks = 10, kCharacters = 15, kHeader = 84, kNames = 85, kFrames = 105 };

extern "C" {
extern Thresholds *DAT_003f3aac;
void *FUN_00248e90(void);
int FUN_0024a9a4(void *);
void FUN_00105470(Widget *, int);     /* hide */
SettingsEntry *FUN_001773e0(int);
int FUN_0025df78(Thresholds *, float);
}

extern "C" void FUN_0024d8ac(Page *self)
{
    int alternate = FUN_0024a9a4(FUN_00248e90());
    int best = 0;
    for (int i = 0; i < kRanks; i++)
        FUN_00105470(self->slots[kNames + kRanks + i].widget, 1);
    for (int i = 0; i < kCharacters; i++) {
        int rank = FUN_0025df78(DAT_003f3aac, FUN_001773e0(i)->points);
        if (rank > best)
            best = rank;
    }
    Slot *header = &self->slots[kHeader];
    if (best >= 2)
        FUN_00105470(header->widget, 0);
    else
        FUN_00105470(header->widget, 1);
    if (best > 5) {
        for (int i = 0; i < kRanks; i++) {
            Slot *name = &self->slots[i + kNames];
            Slot *frame = &self->slots[i + kFrames];
            if (i < best) {
                FUN_00105470(name->widget, 0);
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 6:
                case 7:
                    if (alternate)
                        name->widget->SetFrame(name->base + i + 12);
                    else
                        name->widget->SetFrame(name->base + i);
                    break;
                default:
                    name->widget->SetFrame(name->base + i);
                    break;
                }
                FUN_00105470(frame->widget, 0);
                if (i % 2 == 0)
                    frame->widget->SetFrame(frame->base);
                else
                    frame->widget->SetFrame(frame->base + 1);
            } else {
                FUN_00105470(name->widget, 1);
                FUN_00105470(frame->widget, 1);
            }
        }
    } else {
        for (int i = 0; i < kRanks; i++) {
            Slot *name = &self->slots[i + kNames];
            Slot *frame = &self->slots[i + kFrames];
            if (i < best) {
                FUN_00105470(name->widget, 0);
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 6:
                case 7:
                    if (alternate)
                        name->widget->SetFrame(name->base + i + 12);
                    else
                        name->widget->SetFrame(name->base + i);
                    break;
                default:
                    name->widget->SetFrame(name->base + i);
                    break;
                }
                FUN_00105470(frame->widget, 0);
            } else {
                FUN_00105470(name->widget, 1);
                FUN_00105470(frame->widget, 1);
            }
            switch (i) {
            case 0:
            case 2:
            case 4:
            case 5:
            case 7:
            case 9:
                frame->widget->SetFrame(frame->base);
                break;
            default:
                frame->widget->SetFrame(frame->base + 1);
                break;
            }
        }
    }
}
