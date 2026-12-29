/* HSTMATCH module=EBOOT.BIN start=0x0020507c end=0x002052b8 symbol=FUN_0020507c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): read the motion owner flag through its word at 0x50; exact match verified; names and types await human review. */
extern "C" void FUN_0001ca58(int *, char *, int);
extern "C" void FUN_00206640(void *, int);
extern "C" void FUN_000143b0(char *, char *, ...);
extern "C" int FUN_00000bcc(int);
extern "C" int FUN_00055dd0(int);
extern "C" void FUN_00055eac(int, char *, int);
struct Tag {};
extern "C" void FUN_000b42b4(void *, int *, Tag);
struct MotionOwner {
    char pad00[0x50];
    int unk50;
};
extern "C" void FUN_00092e50(MotionOwner *, int, char *, char *, int, unsigned char);
extern "C" void FUN_0001cb88(int *);
extern int DAT_0030ebf4;
extern char DAT_002ef66c[];
extern char *DAT_002ef598[];
extern char DAT_002ef5dc[];
extern char DAT_002ef600[];
extern char DAT_002ef688[];

struct Obj20507c {
    MotionOwner *owner;
    char pad0[8];
    int *data;
    unsigned int count;
    unsigned int cap;
    char pad1[0x54];
    unsigned char f6c;
};

extern "C" void FUN_0020507c(struct Obj20507c *p, int param_2)
{
    int flag;
    int i;
    char **namep;
    int handle;
    char bufP[64];
    char bufN[256];
    char bufM[256];
    int local;

    flag = p->owner->unk50;
    FUN_0001ca58(&DAT_0030ebf4, DAT_002ef66c, param_2);
    if (p->cap < 6)
        FUN_00206640(&p->data, 6);
    i = 0;
    namep = DAT_002ef598;
    do {
        FUN_000143b0(bufP, *namep, param_2);
        switch (i) {
        case 2:
        case 3:
        case 4:
        case 5:
            FUN_000143b0(bufN, DAT_002ef5dc, 99, bufP);
            break;
        default:
            FUN_000143b0(bufN, DAT_002ef5dc, param_2, bufP);
            break;
        }
        handle = FUN_00000bcc(0x10);
        if (handle != 0)
            handle = FUN_00055dd0(handle);
        local = handle;
        FUN_00055eac(local, bufN, 0);
        if (p->count < p->cap) {
            handle = p->count + 1;
            p->count = handle;
            p->data[handle - 1] = local;
        } else {
            FUN_000b42b4(&p->data, &local, Tag());
        }
        if (flag != 0) {
            switch (i) {
            case 2:
            case 3:
            case 4:
            case 5:
                FUN_000143b0(bufN, DAT_002ef600, 99, bufP);
                break;
            default:
                FUN_000143b0(bufN, DAT_002ef600, param_2, bufP);
                break;
            }
            FUN_000143b0(bufM, DAT_002ef688, param_2);
            FUN_00092e50(p->owner, i, bufN, bufM, 0, p->f6c);
        }
        i++;
        namep++;
    } while (i < 6);
    FUN_0001cb88(&DAT_0030ebf4);
}
