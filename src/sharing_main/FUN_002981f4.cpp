/* HSTMATCH module=hstp_trans_main.prx start=0x002981f4 end=0x002982c0 symbol=FUN_002981f4 lang=c++ */
/* Clone of src/eboot/FUN_00286af8.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern "C" char DAT_003a7904[];
extern "C" void FUN_00297e90(...);
extern "C" void FUN_002984ac();
extern "C" bool FUN_001584a0(void *, int, float);
extern "C" void FUN_00298504(void *);

struct Sub8 {
    char pad[4];
    int field_4;
};

struct Queue {
    char pad[4];
    int *head;
    char pad2[12];
    int *curr;

    bool IsValid() { return head != 0; }
    bool IsAtStart() { return curr == head + 1; }
    bool HasMore() {
        return !(!IsValid() || IsAtStart());
    }
};

struct Obj {
    char pad_0[8];
    Sub8 *field_8;
    Queue *queue;
    char pad_10[0x46];
    unsigned char field_56;
};

extern "C" bool FUN_002981f4(Obj *self)
{
    if (self->field_8->field_4 == 0) {
        FUN_00297e90(DAT_003a7904);
        return false;
    }
    FUN_002984ac();
    bool r = FUN_001584a0(self->field_8, 0, 1.0f);
    if (r) {
        FUN_00298504(self);
    }
    Queue *q = self->queue;
    bool flag = false;
    if (q->head != 0) {
        if (q->HasMore()) {
            flag = true;
        }
    }
    if (flag) {
        self->field_56 = 1;
    }
    return r;
}
