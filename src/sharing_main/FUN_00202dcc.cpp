/* HSTMATCH module=hstp_trans_main.prx start=0x00202dcc end=0x00202e90 symbol=FUN_00202dcc lang=c++ */
/* Clone of src/eboot/FUN_001f483c.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern int DAT_003da704;
extern "C" void FUN_00049624(void *);
extern "C" void FUN_00065058(int, void *);

struct Inner {
    char pad0[8];
    float val;
};

struct Item {
    int pad0;
    Inner **inner;
    int pad8[3];
    float val;
    char pad18[0x1c];
};

struct Container {
    char pad0[0xf0];
    Item items[2];
    int start;
    int end;

    bool IsFinished() const {
        for (int i = start; i <= end; i++) {
            float limit = items[i].inner != 0 ? (*items[i].inner)->val : 0.0f;
            if (items[i].val < limit) {
                return false;
            }
        }
        return true;
    }
};

struct Handle {
    Container *c;
};

struct Obj {
    char pad0[0x3c0];
    Handle *h;
};

extern "C" void FUN_00202dcc(Obj *self)
{
    Handle *h = self->h;
    if (h != 0) {
        if (!h->c->IsFinished()) {
            FUN_00049624(h);
        }
        FUN_00065058(DAT_003da704, self->h);
    }
}
