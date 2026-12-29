/* HSTMATCH module=hstp_trans_main.prx start=0x0020f718 end=0x0020f8e4 symbol=FUN_0020f718 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the screen, its items and labels and the entry are typed; exact match verified; names and types await human review.
   MATCH-PENDING matching idiom: the parameter `slot` is used again for the text of the label, as a number. With a variable of
   its own (or any accessor, member function, iterator or early return tried, about 120 forms) the address of the second item
   is computed only where it is used, 51 words differ. */
#include "hst/quad_config.h"

enum { TEXT_BANK_ENTRY = 7, UNK7C_SHOW_MARK = 2 };

extern "C" {
extern QuadConfig *DAT_003f3474;
const char *FUN_0020d1e0(int bank, int, int id);
void FUN_00113a50(EntryText *);
int FUN_00177d88(short id, void *);
void FUN_00105470(EntrySprite *, int hidden);

/* Shows an entry on the screen: a text in label `row`, and in the three items from `slot` on a mark, the
   value of the current column and the picture that 0x00177d88 chooses. */
void FUN_0020f718(QuadScreen *self, EntryInfo *entry, int slot, int row)
{
    EntryItem *mark = &self->items[slot];
    EntryItem *value = &self->items[slot + 1];
    EntryItem *kind = &self->items[slot + 2];
    int column = DAT_003f3474->unk4c;

    slot = (int)FUN_0020d1e0(TEXT_BANK_ENTRY, 0, entry->unk20);
    EntryLabel *label = &self->labels[row];
    EntryText *text = label->text;
    text->str = (const char *)slot;
    text->visible = 1;
    FUN_00113a50(text);

    value->SetFrame(entry->slots[column].v);

    switch (FUN_00177d88(entry->id, &entry->unk68)) {
    case 1:
        kind->SetFrame(0);
        break;
    case 2:
        kind->SetFrame(2);
        break;
    case 3:
        kind->SetFrame(1);
        break;
    case 4:
        kind->SetFrame(3);
        break;
    case 5:
        kind->SetFrame(4);
        break;
    default:
        kind->SetFrame(0);
        break;
    }

    if (entry->unk7c == UNK7C_SHOW_MARK)
        FUN_00105470(mark->spr, 0);
    else
        FUN_00105470(mark->spr, 1);
}
}
