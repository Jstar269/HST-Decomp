/* HSTMATCH module=hstp_trans_main.prx start=0x00166c04 end=0x00166d00 symbol=FUN_00166c04 lang=c++ */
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
extern char DAT_00385668[];
extern char DAT_00385648[];
extern char DAT_0038566c[];
extern char DAT_00385674[];
void *FUN_00000bcc(unsigned size);
void FUN_00105470(UiNode *, int hidden);
UiNode *FUN_00108124(WidgetNode *, const char *name);
Widget *FUN_0010873c(void *memory);
WidgetNode *FUN_00109304(Widget *, const char *name, int);
void FUN_00109a44(Widget *, const char *name, int);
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
extern "C" void FUN_00166c04(PanelHost *self)
{
  if (self->widgetA != 0)
    DeleteWidget(self->widgetA);
  Widget *widget = (Widget *)FUN_00000bcc(sizeof(Widget));
  if (widget != 0)
    widget = FUN_0010873c(widget);
  self->widgetA = widget;
  FUN_00109a44(widget, DAT_00385648, 0);
  WidgetNode *root = FUN_00109304((Widget *)self->widgetA, DAT_00385668, 0);
  if (root != 0) {
    UiNode *first = FUN_00108124(root, DAT_0038566c);
    if (first != 0) {
      self->node[0] = first;
      FUN_00105470(first, 1);
    }
    UiNode *second = FUN_00108124(root, DAT_00385674);
    if (second != 0) {
      self->node[1] = second;
      FUN_00105470(second, 1);
    }
  }
}
