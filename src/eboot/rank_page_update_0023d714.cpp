/* HSTMATCH module=EBOOT.BIN start=0x0023d714 end=0x0023dab8 symbol=FUN_0023d714 lang=c++ */
/* Clone of src/sharing_main/rank_page_update_0024d8ac.cpp (hstclone.py tag r25a): addresses substituted; exact match verified; names and types await human review. */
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
extern Thresholds *DAT_0034a77c;
void *FUN_00238d58(void);
int FUN_0023a80c(void *);
void FUN_000ffb3c(Widget *, int);     /* hide */
SettingsEntry *FUN_0016b21c(int);
int FUN_0024dd40(Thresholds *, float);
}

extern "C" void FUN_0023d714(Page *self)
{
    int alternate = FUN_0023a80c(FUN_00238d58());
    int best = 0;
    for (int i = 0; i < kRanks; i++)
        FUN_000ffb3c(self->slots[kNames + kRanks + i].widget, 1);
    for (int i = 0; i < kCharacters; i++) {
        int rank = FUN_0024dd40(DAT_0034a77c, FUN_0016b21c(i)->points);
        if (rank > best)
            best = rank;
    }
    Slot *header = &self->slots[kHeader];
    if (best >= 2)
        FUN_000ffb3c(header->widget, 0);
    else
        FUN_000ffb3c(header->widget, 1);
    if (best > 5) {
        for (int i = 0; i < kRanks; i++) {
            Slot *name = &self->slots[i + kNames];
            Slot *frame = &self->slots[i + kFrames];
            if (i < best) {
                FUN_000ffb3c(name->widget, 0);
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
                FUN_000ffb3c(frame->widget, 0);
                if (i % 2 == 0)
                    frame->widget->SetFrame(frame->base);
                else
                    frame->widget->SetFrame(frame->base + 1);
            } else {
                FUN_000ffb3c(name->widget, 1);
                FUN_000ffb3c(frame->widget, 1);
            }
        }
    } else {
        for (int i = 0; i < kRanks; i++) {
            Slot *name = &self->slots[i + kNames];
            Slot *frame = &self->slots[i + kFrames];
            if (i < best) {
                FUN_000ffb3c(name->widget, 0);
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
                FUN_000ffb3c(frame->widget, 0);
            } else {
                FUN_000ffb3c(name->widget, 1);
                FUN_000ffb3c(frame->widget, 1);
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
