/* HSTMATCH module=EBOOT.BIN start=0x00200f48 end=0x00201114 symbol=FUN_00200f48 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the screen, its items and labels and the entry are typed; exact match verified; names and types await human review.
   MATCH-PENDING matching idiom: the parameter `slot` is used again for the text of the label, as a number. With a variable of
   its own (or any accessor, member function, iterator or early return tried, about 120 forms) the address of the second item
   is computed only where it is used, 51 words differ. */
#include "hst/quad_config.h"

enum { TEXT_BANK_ENTRY = 7, UNK7C_SHOW_MARK = 2 };

extern "C" {
extern QuadConfig *DAT_0034a13c;
const char *FUN_001fea10(int bank, int, int id);
void FUN_0010d4a8(EntryText *);
int FUN_0016bb98(short id, void *);
void FUN_000ffb3c(EntrySprite *, int hidden);

/* Shows an entry on the screen: a text in label `row`, and in the three items from `slot` on a mark, the
   value of the current column and the picture that 0x0016bb98 chooses. */
void FUN_00200f48(QuadScreen *self, EntryInfo *entry, int slot, int row)
{
    EntryItem *mark = &self->items[slot];
    EntryItem *value = &self->items[slot + 1];
    EntryItem *kind = &self->items[slot + 2];
    int column = DAT_0034a13c->unk4c;

    slot = (int)FUN_001fea10(TEXT_BANK_ENTRY, 0, entry->unk20);
    EntryLabel *label = &self->labels[row];
    EntryText *text = label->text;
    text->str = (const char *)slot;
    text->visible = 1;
    FUN_0010d4a8(text);

    value->SetFrame(entry->slots[column].v);

    switch (FUN_0016bb98(entry->id, &entry->unk68)) {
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
        FUN_000ffb3c(mark->spr, 0);
    else
        FUN_000ffb3c(mark->spr, 1);
}
}
