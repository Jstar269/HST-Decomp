/* HSTMATCH module=hstp_trans_main.prx start=0x0027cef0 end=0x0027d46c symbol=FUN_0027cef0 lang=c++ rodata=0x002daef0 */
/* Reconstruction by an AI agent: port of FUN_0026bf18.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

#pragma exceptions off

typedef unsigned char u8;
typedef unsigned int u32;

class SubBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual int slot10();
};

class Sub1 : public SubBase {
public:
    u8 pad[88];
    int field_5c;
    u8 pad2[172];
};

class Sub2 : public SubBase {
public:
    u8 pad[1500];
};

class Sub3 : public SubBase {
public:
    u8 pad[968];
};

class Sub4 : public SubBase {
public:
    u8 pad[136];
};

class Sub5 : public SubBase {
public:
    u8 pad[108];
};

class MainObj {
public:
    int *sub0;          // 0
    Sub1 sub1;          // 4
    Sub2 sub2;          // 272
    Sub3 sub3;          // 1776
    Sub4 sub4;          // 2748
    Sub5 sub5;          // 2888
    void *active_sub;   // 3000
    u8 byte_3004;       // 3004
    u8 pad3005[11];     // 3005
    int state;          // 3016
    int prev_state;     // 3020
    int field_3024;     // 3024
    int field_3028;     // 3028
    u8 byte_3032;       // 3032
};

extern "C" int DAT_003751d4;
extern "C" u8 DAT_003eaaf6;
extern "C" int DAT_003f3458;

extern "C" void FUN_0001dc34(int, int);
extern "C" void FUN_0001de88(int, int, int);
extern "C" void FUN_00108f54(void *, ...);
extern "C" void FUN_0026db2c(void *);
extern "C" void FUN_0026ffec(void *);
extern "C" void FUN_002700c0(void *);
extern "C" void FUN_001e7d1c(int);
extern "C" int FUN_001e7d7c(int);
extern "C" void FUN_002b0e70(int, int);
extern "C" const char DAT_003a6dcc[], DAT_003a6df8[], DAT_003a6e00[];
extern "C" void FUN_0027cc14(const char *, const char *, const char *, int);
extern "C" void FUN_0027cef0(MainObj *self, int new_state);

void FUN_0027cef0(MainObj *self, int new_state) {
    FUN_0001dc34(DAT_003751d4, 0x2000);
    FUN_0001de88(DAT_003751d4, 0x2000, 1);
    FUN_0001dc34(DAT_003751d4, 0x4000);
    FUN_0001de88(DAT_003751d4, 0x4000, 1);

    self->prev_state = self->state;
    self->state = new_state;
    self->field_3024 = 0;
    self->field_3028 = 40;

    switch (self->state) {
    default:
        DAT_003eaaf6 = 0;
        self->byte_3004 = 0;
        self->state = 0;
        FUN_00108f54(&self->sub1, 1);
        FUN_00108f54(&self->sub2, 1);
        FUN_0026db2c(&self->sub3);
        FUN_00108f54(&self->sub4, 1);
        FUN_00108f54(&self->sub5, 1);
        break;

    case 1:
        DAT_003eaaf6 = 0;
        self->sub1.slot6();
        self->sub2.slot7();
        self->sub3.slot7();
        self->sub4.slot7();
        self->sub5.slot7();
        self->active_sub = &self->sub1;
        break;

    case 2:
        self->sub1.slot7();
        if (self->prev_state == 4) {
            FUN_0026ffec(&self->sub2);
        } else if (self->prev_state == 5) {
            FUN_002700c0(&self->sub2);
        } else {
            self->sub2.slot6();
        }
        self->sub3.slot7();
        self->sub4.slot7();
        self->sub5.slot7();
        self->active_sub = &self->sub2;
        break;

    case 3:
        self->sub1.slot7();
        self->sub2.slot7();
        self->sub3.slot6();
        self->sub4.slot7();
        self->sub5.slot7();
        self->active_sub = &self->sub3;
        break;

    case 4:
        self->sub1.slot7();
        self->sub2.slot7();
        self->sub3.slot7();
        self->sub4.slot6();
        self->sub5.slot7();
        self->active_sub = &self->sub4;
        break;

    case 5:
        self->sub1.slot7();
        self->sub2.slot7();
        self->sub3.slot7();
        self->sub4.slot7();
        self->sub5.slot6();
        self->active_sub = &self->sub5;
        break;

    case 6: {
        self->byte_3032 = 0;
        bool flag = true;
        switch (self->prev_state) {
        case 1:
            if (self->sub1.field_5c == 4) {
                switch (self->sub1.slot10()) {
                case 0:
                    FUN_0027cc14(DAT_003a6dcc, DAT_003a6df8, DAT_003a6e00, 810);
                    for (;;) {}
                    break;
                case 1:
                    FUN_001e7d1c(DAT_003f3458);
                    break;
                case 2:
                    FUN_001e7d1c(DAT_003f3458);
                    flag = false;
                    break;
                default:
                    break;
                }
            } else if (self->sub1.field_5c == 10) {
                FUN_001e7d1c(DAT_003f3458);
            } else {
                switch (self->sub1.slot10()) {
                case 0:
                    FUN_00108f54(&self->sub1, 1);
                    FUN_00108f54(&self->sub2, 1);
                    FUN_0026db2c(&self->sub3);
                    FUN_00108f54(&self->sub4, 1);
                    FUN_00108f54(&self->sub5, 1);
                    FUN_0027cef0(self, 2);
                    break;
                case 1:
                    self->byte_3032 = 1;
                    break;
                case 2:
                    FUN_0027cef0(self, 5);
                    break;
                }
            }
            break;

        case 2:
            if (self->sub0[23] == 1) {
                FUN_0027cef0(self, 4);
            } else {
                FUN_001e7d1c(DAT_003f3458);
            }
            flag = false;
            break;

        case 3:
        case 4:
            FUN_001e7d1c(DAT_003f3458);
            flag = false;
            break;

        case 5:
            FUN_00108f54(&self->sub1);
            FUN_00108f54(&self->sub2, 1);
            FUN_0026db2c(&self->sub3);
            FUN_00108f54(&self->sub4, 1);
            FUN_00108f54(&self->sub5, 1);
            self->state = 5;
            FUN_0027cef0(self, 2);
            break;

        case 0:
        case 6:
        default:
            FUN_00108f54(&self->sub1, 1);
            FUN_00108f54(&self->sub2, 1);
            FUN_0026db2c(&self->sub3);
            FUN_00108f54(&self->sub4, 1);
            FUN_00108f54(&self->sub5, 1);
            break;

        case 7:
            break;
        }

        if (flag && self->state == 6) {
            int uVar2 = FUN_001e7d7c(DAT_003f3458);
            FUN_002b0e70(uVar2, 0x18);
        }
        break;
    }
    }
}
