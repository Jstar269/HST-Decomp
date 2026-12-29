/* HSTMATCH module=EBOOT.BIN start=0x0015a62c end=0x0015a728 symbol=FUN_0015a62c lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: readability pass; and by an AI agent (Claude Code, claude-opus-5-6): the old widget is deleted by an inline function, and the widget and its nodes are typed pointers in place of numbers; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/panel_host.h"

/* The owned widget is deleted through its virtual destructor. */
struct Widget {
  virtual ~Widget();
  char pad04[0x54 - 4];
};
struct WidgetNode;

extern "C" {
extern char DAT_002de0ac[];
extern char DAT_002de08c[];
extern char DAT_002de0b0[];
extern char DAT_002de0b8[];
void *FUN_00000bcc(unsigned size);
void FUN_000ffb3c(UiNode *, int hidden);
UiNode *FUN_001026b8(WidgetNode *, const char *name);
Widget *FUN_00102e38(void *memory);
WidgetNode *FUN_001039d8(Widget *, const char *name, int);
void FUN_00104118(Widget *, const char *name, int);
}

/* Deletes a widget and clears its place. */
static inline void DeleteWidget(void *&widget)
{
  if (widget != 0) {
    delete (Widget *)widget;
    widget = 0;
  }
}

/* Rebuild the first widget: delete the old one, construct a new one, load its layout and look up the two nodes. */
extern "C" void FUN_0015a62c(PanelHost *self)
{
  if (self->widgetA != 0)
    DeleteWidget(self->widgetA);
  Widget *widget = (Widget *)FUN_00000bcc(sizeof(Widget));
  if (widget != 0)
    widget = FUN_00102e38(widget);
  self->widgetA = widget;
  FUN_00104118(widget, DAT_002de08c, 0);
  WidgetNode *root = FUN_001039d8((Widget *)self->widgetA, DAT_002de0ac, 0);
  if (root != 0) {
    UiNode *first = FUN_001026b8(root, DAT_002de0b0);
    if (first != 0) {
      self->node[0] = first;
      FUN_000ffb3c(first, 1);
    }
    UiNode *second = FUN_001026b8(root, DAT_002de0b8);
    if (second != 0) {
      self->node[1] = second;
      FUN_000ffb3c(second, 1);
    }
  }
}
