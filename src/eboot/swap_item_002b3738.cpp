/* HSTMATCH module=EBOOT.BIN start=0x002b3738 end=0x002b39d8 symbol=FUN_002b3738 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
/* Swap of 100-byte struct; unrolled copy loops generated via operator=; exact match verified; names and types await human review. */

struct Item {
    int f0;
    char name[32];
    char desc[32];
    char c68;
    char c69;
    char c70;
    unsigned char u71;
    unsigned char u72;
    char c73;
    char c74;
    char c75;
    int f76;
    int f80;
    char extra[16];
};

extern "C" void FUN_002b3738(Item *a, Item *b)
{
    Item tmp;
    tmp = *a;
    *a = *b;
    *b = tmp;
}
