/* HSTMATCH module=hstp_trans_main.prx start=0x00260668 end=0x002607c4 symbol=FUN_00260668 lang=c++ */
/* Clone of src/eboot/deleting_dtor_00250314.cpp (hstclone.py tag dsn45): addresses substituted; exact match verified; MATCH-PENDING matching idiom: the address of a member is tested for null twice; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern "C" {
void FUN_00000a00(void *);
void FUN_00186164(void *, short);
void FUN_001087a8(void *, short);
extern void *DAT_003b2c14;
}

struct BaseObj {
    virtual ~BaseObj();
};

struct Item {};

struct False {};

struct MyClass {
    void *vtable;
    char pad04[476 - 4];
    BaseObj *arr[16];
    BaseObj *unk540;
    char pad544[848 - 544];
    Item **items;
    int items_cnt;
};

extern "C" MyClass *FUN_00260668(MyClass *self, short flags, False)
{
    if (self != 0) {
        self->vtable = &DAT_003b2c14;

        for (int i = 0; i < 16; ++i) {
            if (self->arr[i] != 0) {
                delete self->arr[i];
                self->arr[i] = 0;
            }
        }

        if (self->unk540 != 0) {
            delete self->unk540;
            self->unk540 = 0;
        }

        int a1 = self->items_cnt;
        Item **s0 = self->items;
        Item **end = (Item **)((char *)s0 + (a1 << 2));
        int more = (s0 == end) ^ 1;
        if (more) {
            do {
                if (*s0 != 0) {
                    FUN_00000a00(*s0);
                }
                a1 = self->items_cnt;
                s0++;
                more = (s0 == (Item **)((char *)self->items + (a1 << 2))) ^ 1;
            } while (more);
        }

        self->items_cnt -= a1;

        if (&self->items != 0 && &self->items != 0) {
            FUN_00186164(&self->items, 0);
        }
        FUN_001087a8(self, 0);

        if (flags > 0) {
            FUN_00000a00(self);
        }
    }
    return self;
}
