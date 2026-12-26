/* HSTMATCH module=hstp_trans_main.prx start=0x001f3d7c end=0x001f3fb8 symbol=FUN_001f3d7c lang=c++ rodata=0x002d914c */
/* Clone of src/eboot/display_result_numbers_001e5b64.cpp (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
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
    Data *FUN_001fc5c8();
    void FUN_00116fd4(Widget *, int);
    void FUN_00105470(Icon *, int);
    int FUN_001fd6d4(Data *);
    void FUN_001177b4(Widget *, float, int);
}
extern "C" void FUN_001f3d7c(ResultPage *p)
{
    int a = FUN_001fc5c8()->a;
    int c = FUN_001fc5c8()->c;
    float b = FUN_001fc5c8()->b;
    int d = FUN_001fc5c8()->d;
    int e = FUN_001fc5c8()->e;
    Display &one = p->fields[0];
    Display &two = p->fields[1];
    Display &three = p->fields[2];
    Display &four = p->fields[3];
    Display &five = p->fields[4];
    Icon *&first = p->first;
    Icon *&second = p->second;
    one.widget->m(0);
    FUN_00116fd4(one.widget, c);
    FUN_00105470(first, 0);
    switch (FUN_001fd6d4(FUN_001fc5c8())) {
        case 5: first->frame = first->base; break;
        case 4: first->frame = first->base + 1; break;
        case 3: first->frame = first->base + 2; break;
        case 2: first->frame = first->base + 3; break;
        case 1: first->frame = first->base + 4; break;
        case 0: first->frame = first->base + 5; break;
    }
    two.widget->m(0);
    FUN_00116fd4(two.widget, a);
    three.widget->m(0);
    FUN_001177b4(three.widget, b, 0);
    FUN_00105470(second, 0);
    int frame = FUN_001fc5c8()->frame;
    second->frame = second->base + frame;
    four.widget->m(0);
    FUN_00116fd4(four.widget, d);
    five.widget->m(0);
    FUN_00116fd4(five.widget, e);
}
