/* HSTMATCH module=EBOOT.BIN start=0x001e5b64 end=0x001e5da0 symbol=FUN_001e5b64 lang=c++ rodata=0x002c8d0c */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_widgets.h"
struct Widget { virtual void d0(); virtual void m(int); };
struct Icon { char pad[36]; int frame, base; };
struct Display { int unk0; Widget *widget; int unk8; };
struct ResultPage : ResultWidgetTable {
    Icon *first;
    char pad1d84[56];
    Icon *second;
    char pad1dc0[96];
    Display fields[5];
};
struct Data {
    char pad[0x108c];
    int a;
    float b;
    int c, d, unk109c, unk10a0, e;
    char pad10a8[32];
    int frame;
};
extern "C" {
    Data *FUN_001ee200();
    void FUN_0010f5d4(Widget *, int);
    void FUN_000ffb3c(Icon *, int);
    int FUN_001ef2d8(Data *);
    void FUN_0010f9d8(Widget *, float, int);
}
extern "C" void FUN_001e5b64(ResultPage *p)
{
    int a = FUN_001ee200()->a;
    int c = FUN_001ee200()->c;
    float b = FUN_001ee200()->b;
    int d = FUN_001ee200()->d;
    int e = FUN_001ee200()->e;
    Display &one = p->fields[0];
    Display &two = p->fields[1];
    Display &three = p->fields[2];
    Display &four = p->fields[3];
    Display &five = p->fields[4];
    Icon *&first = p->first;
    Icon *&second = p->second;
    one.widget->m(0);
    FUN_0010f5d4(one.widget, c);
    FUN_000ffb3c(first, 0);
    switch (FUN_001ef2d8(FUN_001ee200())) {
        case 5: first->frame = first->base; break;
        case 4: first->frame = first->base + 1; break;
        case 3: first->frame = first->base + 2; break;
        case 2: first->frame = first->base + 3; break;
        case 1: first->frame = first->base + 4; break;
        case 0: first->frame = first->base + 5; break;
    }
    two.widget->m(0);
    FUN_0010f5d4(two.widget, a);
    three.widget->m(0);
    FUN_0010f9d8(three.widget, b, 0);
    FUN_000ffb3c(second, 0);
    int frame = FUN_001ee200()->frame;
    second->frame = second->base + frame;
    four.widget->m(0);
    FUN_0010f5d4(four.widget, d);
    five.widget->m(0);
    FUN_0010f5d4(five.widget, e);
}
