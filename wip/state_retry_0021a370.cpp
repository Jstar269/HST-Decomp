/* HSTMATCH module=EBOOT.BIN start=0x0021a370 end=0x0021a6bc symbol=FUN_0021a370 lang=c++ */
/* Unreviewed near reconstruction; interface slots and shared state types require evidence. */
struct Widget {
    char unk00[0x24];
    int value1;
    int value2;
    void SetValue(int value) { value1 = value; value2 = value; }
};
struct Interface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
};
struct State {
    char unk00[0x54];
    unsigned char flag;
    char unk55[0xf];
    Widget *widgets[30];
    int unkdc;
    void *other;
    Interface *iface;
    int index;
    int values[7];
    int unk108;
    int unk10c;
    int unk110;
};
struct Global { char unk00[0x80]; int count; };
struct Row { int unk00; int unk04; int base; };
extern "C" {
extern int DAT_002efdb4, DAT_002efdc0, DAT_002efdcc, DAT_002efdd8, DAT_002efde4, DAT_002efdf0, DAT_002efdfc;
extern int DAT_002efe08, DAT_002efe14, DAT_002efe20, DAT_002efe2c, DAT_002efe38, DAT_002efe44, DAT_002efe50;
extern Row DAT_002efdac[];
extern int DAT_002efb40[];
extern Global *DAT_003415a8;
void FUN_0010b8cc(Interface *, int, int);
int FUN_001fea10(int, int, int);
void FUN_00110a78(void *, int, int);
void FUN_00103540(void *, float);
void FUN_000ffb3c(Widget *, int);
unsigned long long FUN_00022178(int);
unsigned long long FUN_0000c07c(unsigned long long, unsigned long long);
unsigned long long FUN_00021ac0(unsigned long long, unsigned long long);
int FUN_00022254(unsigned long long);
}
// 211/211 words, 28 differ: 13 repeated a1/t0 pairs and the same
// register pair in the table lookup. Member and free setter forms agree.
// The unsigned-long-long helper calls preserve the retail double ABI.
extern "C" void FUN_0021a370(State *self)
{
    self->iface->v10();
    FUN_0010b8cc(self->iface, self->index, 2);
    self->widgets[0]->SetValue(self->values[0] + DAT_002efdb4);
    self->widgets[1]->SetValue(self->values[1] + DAT_002efdc0);
    self->widgets[2]->SetValue(self->values[2] + DAT_002efdcc);
    self->widgets[3]->SetValue(self->values[3] + DAT_002efdd8);
    self->widgets[4]->SetValue(self->values[4] + DAT_002efde4);
    self->widgets[5]->SetValue(self->values[5] + DAT_002efdf0);
    self->widgets[6]->SetValue(self->values[6] + DAT_002efdfc);
    self->widgets[7]->SetValue(self->values[0] + DAT_002efe08);
    self->widgets[8]->SetValue(self->values[1] + DAT_002efe14);
    self->widgets[9]->SetValue(self->values[2] + DAT_002efe20);
    self->widgets[10]->SetValue(self->values[3] + DAT_002efe2c);
    self->widgets[11]->SetValue(self->values[4] + DAT_002efe38);
    self->widgets[12]->SetValue(self->values[5] + DAT_002efe44);
    self->widgets[13]->SetValue(self->values[6] + DAT_002efe50);
    if (self->other) {
        int value = FUN_001fea10(18, 33, DAT_002efb40[self->values[self->index]]);
        FUN_00110a78(self->other, value, 1);
        FUN_00103540(self->other, 100000.0f);
    }
    self->unk10c = 0;
    self->unk110 = 0;
    self->flag = 0;
    int count = DAT_003415a8->count;
    for (int i = 0; i < 7; ++i) {
        unsigned long long power = FUN_0000c07c(0x4024000000000000ULL, FUN_00022178(i));
        int n = FUN_00022254(FUN_00021ac0(FUN_00022178(count), power));
        int digit = n % 10;
        int index = 29 - i;
        if (i != 0 && n <= 0) {
            FUN_000ffb3c(self->widgets[index], 1);
        } else {
            FUN_000ffb3c(self->widgets[index], 0);
            self->widgets[index]->SetValue(digit + DAT_002efdac[index].base);
        }
    }
}
// near miss from lane terraflex-20261205 (unreviewed)
