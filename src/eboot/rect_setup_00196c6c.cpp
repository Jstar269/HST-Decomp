/* HSTMATCH module=EBOOT.BIN start=0x00196c6c end=0x00196ef4 symbol=FUN_00196c6c lang=c++ data=0x002e17d0 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the elements and their values are one array each and a wide element is placed by one inline function; exact match verified; names and types await human review. Data: its table is defined in place and placed with data=. */
#include "hst/rect_page.h"

#define TYPE_FOUR 10    /* four wide elements, one with each of the values 0 to 3 added */
#define TYPE_NONE 9     /* no wide element */

extern "C" void FUN_000ffb3c(RectElem *, int);

static inline void SetupRect(RectElem *elem, const RectEntry *entry)
{
    elem->x = entry->x;
    elem->y = entry->y - 3;
    elem->x2 = elem->x + (int)(entry->w * 20.0f);
    elem->y2 = elem->y + (int)(entry->h * 20.0f);
}

/* Takes the next wide element into use, if there is one left. */
static inline void PlaceWide(RectPage *page, int *count, const int &add, const RectEntry *entry)
{
    if (*count < RECT_PAGE_WIDE) {
        int i = *count + RECT_PAGE_FIRST_WIDE;
        RectElem *elem = page->elem[i];
        FUN_000ffb3c(elem, 0);
        int value = page->vals[i] + add;
        elem->unk24 = value;
        elem->unk28 = value;
        SetupRect(elem, entry);
        (*count)++;
    }
}

/* Places the elements of an entry: a small one and, by its type, four wide ones, one or none. */
extern "C" void FUN_00196c6c(RectPage *page, int *smallCount, int *wideCount, int type, const RectEntry *entry)
{
    if (*smallCount < RECT_PAGE_SMALL) {
        RectElem *elem = page->elem[*smallCount];
        FUN_000ffb3c(elem, 0);
        SetupRect(elem, entry);
        (*smallCount)++;
    }
    if (type == TYPE_FOUR) {
        int offsets[4] = {0, 1, 2, 3};
        for (int i = 0; i < 4; i++)
            PlaceWide(page, wideCount, offsets[i], entry);
    } else if (type != TYPE_NONE) {
        PlaceWide(page, wideCount, type, entry);
    }
}
