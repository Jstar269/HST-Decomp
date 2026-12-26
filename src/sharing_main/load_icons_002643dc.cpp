/* HSTMATCH module=hstp_trans_main.prx start=0x002643dc end=0x002645b8 symbol=FUN_002643dc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
struct Actor_002643dc { char pad_00[0x1b4]; int id; };
struct Owner_002643dc { char pad_00[0x50]; Actor_002643dc *actor; };
struct Info_002643dc { char pad_00[0x24]; unsigned char alt; };
struct Slot_002643dc { char pad_00[0x18]; Info_002643dc info; char pad_3d[0x120 - 0x3d]; };
extern "C" Slot_002643dc DAT_003eaaf0[];
extern "C" Owner_002643dc *DAT_003f468c[];
extern "C" char DAT_003b7ebc[];
extern "C" const char DAT_003a5930[], DAT_003a5948[], DAT_003a5974[], DAT_003a5990[], DAT_003a59bc[], DAT_003a59e8[];
extern "C" const char DAT_003a5a14[], DAT_003a5a30[], DAT_003a5a4c[], DAT_003a5a7c[];
extern "C" void FUN_0001c5f4(void *, const char *, ...);
extern "C" void FUN_0001c73c(void *);
extern "C" void FUN_00094ce4(Owner_002643dc *, int, const char *, const char *, int, int);
extern "C" int FUN_000143b0(char *, const char *, ...);
extern "C" void FUN_002643dc(int index)
{
    Info_002643dc *info = &DAT_003eaaf0[index].info;
    Owner_002643dc **owner = &DAT_003f468c[index];
    int id = (*owner)->actor ? (*owner)->actor->id : 0;
    if (id >= 15) {
        FUN_0001c5f4(DAT_003b7ebc, DAT_003a5930);
        if (!info->alt) {
            FUN_00094ce4(*owner, 0, DAT_003a5948, DAT_003a5974, 0, 1);
            FUN_00094ce4(*owner, 1, DAT_003a5990, DAT_003a5974, 0, 1);
        } else {
            FUN_00094ce4(*owner, 0, DAT_003a59bc, DAT_003a5974, 0, 1);
            FUN_00094ce4(*owner, 1, DAT_003a59e8, DAT_003a5974, 0, 1);
        }
        FUN_0001c73c(DAT_003b7ebc);
    } else {
        FUN_0001c5f4(DAT_003b7ebc, DAT_003a5a14, id);
        char second[256];
        char first[256];
        FUN_000143b0(second, DAT_003a5a30, id);
        FUN_000143b0(first, DAT_003a5a4c, id, id);
        FUN_00094ce4(*owner, 0, first, second, 0, 1);
        FUN_000143b0(first, DAT_003a5a7c, id, id);
        FUN_00094ce4(*owner, 1, first, second, 0, 1);
        FUN_0001c73c(DAT_003b7ebc);
    }
}
