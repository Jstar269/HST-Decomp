/* HSTMATCH module=hstp_trans_main.prx start=0x00263808 end=0x0026396c symbol=FUN_00263808 lang=c99 */
/* Reconstruction by an AI agent: port of lane_sync_002534b4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"
#include "hst/info_rec.h"

/* Widget array and its length at 0x10 / 0x14. */
typedef struct WidgetList {
    char pad0[0x10];
    void **widgets;             /* 0x10 */
    int count;                  /* 0x14 */
} WidgetList;

#define LANE_SLOTS 5

typedef struct LaneSync {
    WidgetList *tabs;           /* 0x00 one widget per record id, hidden unless it is the selected record's */
    PaneItem *item;             /* 0x04 item whose range follows the selection */
    int base;                   /* 0x08 */
    void *rowA[LANE_SLOTS];     /* 0x0c slot widgets of the first row */
    void *rowB[LANE_SLOTS];     /* 0x20 slot widgets of the second row */
    int pad34;                  /* 0x34 */
    int court_id_num;           /* 0x38 */
    int record[1];              /* 0x3c record id of each lane */
} LaneSync;

extern void *DAT_003f3b1c;
extern const char DAT_003a5740[];
extern const char DAT_003a576c[];
extern const char DAT_003a5798[];
extern InfoRec *FUN_00290230(void *, int);
extern void FUN_00105470(void *, int);
extern void FUN_0026396c(const char *, ...);

/* Shows only the selected record's tab widget, moves the item range to base + the record's first value and lights the slots
   of both rows up to the record's counts. */
void FUN_00263808(LaneSync *self, int lane)
{
    int a, b, c;
    int record;
    InfoRec *info;
    WidgetList *g;
    PaneItem *t;
    int i;
    unsigned j;
    int sum;

    if (!(lane >= 0 && lane < self->court_id_num)) {
        FUN_0026396c(DAT_003a5740, DAT_003a576c, DAT_003a5798, 122);
        for (;;) {
        }
    }
    record = self->record[lane];
    info = FUN_00290230(DAT_003f3b1c, record);
    a = 0;
    b = 0;
    c = 0;
    if (info != 0) {
        a = info->unkA;
        b = info->slotsA;
        c = info->slotsB;
    }
    g = self->tabs;
    /* matching idiom: the unsigned index keeps MWCC from strength-reducing this loop (retail recomputes the offset) */
    for (i = 0; i < g->count; i++)
        FUN_00105470(g->widgets[(unsigned)i], i != record - 1);
    sum = self->base + a;
    t = self->item;
    t->unk24 = sum;
    t->unk28 = sum;
    for (j = 0; j < LANE_SLOTS; j++)
        FUN_00105470(self->rowA[j], (int)j >= b);
    for (j = 0; j < LANE_SLOTS; j++)
        FUN_00105470(self->rowB[j], (int)j >= c);
}
