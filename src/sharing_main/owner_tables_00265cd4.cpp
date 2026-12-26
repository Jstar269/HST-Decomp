/* HSTMATCH module=hstp_trans_main.prx start=0x00265cd4 end=0x002660d0 symbol=FUN_00265cd4 lang=c++ */
/* Clone of src/eboot/owner_tables_00255824.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void setMask(unsigned);
};
struct Entry {
    unsigned char pad0[0x4];
    short value;
    unsigned char pad6[0x1a];
    Target* target;
    int unk24;
};
struct OwnerTables {
    Entry* entries[4][41];
    int base[3];
    int state[4];
    unsigned char ready;
    unsigned char pad2AD[0x3];
    int first[4];
    int second[4];
    unsigned char mode;
    unsigned char pad2D1[0x3];
    int index;
    unsigned char flag[4];
    unsigned char enabled[4];
    Target* left[4];
    Target* right[4];
    Entry* extra[4];
    Target* third[4];
    Target* one[4];
    Target* group[4][4];
    Target* optional[5][4];
    int values[4];
};

extern char *DAT_003a6168[];
extern char DAT_003a620c[], DAT_003a6214[], DAT_003a621c[], DAT_003a622c[], DAT_003a6234[];
extern "C" int FUN_000143b0(char *, const char *, ...);
extern "C" Entry *FUN_00108124(void *, const char *);

inline void bindTarget(Target *&out, Entry *entry)
{
    if (entry) {
        out = entry->target;
        out->setMask(0x80000000);
    } else {
        out = 0;
    }
}

extern "C" void FUN_00265cd4(OwnerTables *p, int mode, void **pair, void **owners)
{
    char name[64];
    p->mode = mode;
    p->index = 0;
    for (int i = 0; i < 41; ++i) {
        if (p->mode) {
            FUN_000143b0(name, DAT_003a620c, DAT_003a6168[i]);
            p->entries[0][i] = FUN_00108124(pair[0], name);
            p->entries[1][i] = FUN_00108124(pair[1], name);
            if (i == 36) {
                p->values[0] = p->entries[0][i]->value;
                p->values[1] = p->entries[1][i]->value;
            }
        } else {
            FUN_000143b0(name, DAT_003a6214, DAT_003a6168[i]);
            p->entries[0][i] = FUN_00108124(owners[0], name);
            p->entries[1][i] = FUN_00108124(owners[1], name);
            p->entries[2][i] = FUN_00108124(owners[2], name);
            p->entries[3][i] = FUN_00108124(owners[3], name);
            if (i == 36) {
                if (p->entries[0][i]) p->values[0] = p->entries[0][i]->value;
                if (p->entries[1][i]) p->values[1] = p->entries[1][i]->value;
                if (p->entries[2][i]) p->values[2] = p->entries[2][i]->value;
                if (p->entries[3][i]) p->values[3] = p->entries[3][i]->value;
            }
        }
    }
    p->base[0] = p->entries[0][6] ? p->entries[0][6]->unk24 : 0;
    p->base[1] = p->entries[0][10]->unk24;
    p->base[2] = p->entries[0][5]->unk24;
    unsigned k = 0;
    do {
        p->first[k] = 0;
        p->second[k] = 0;
    } while (++k < 4);
    int count = mode ? 2 : 4;
    for (int i = 0; i < count; ++i) {
        Entry **row = p->entries[i];
        if (row[1]) p->one[i] = row[1]->target;
        if (row[3]) p->third[i] = row[3]->target;
        p->group[i][0] = row[16]->target;
        p->group[i][1] = row[17]->target;
        p->group[i][2] = row[18]->target;
        p->group[i][3] = row[19]->target;
        p->group[i][0]->setMask(0x80000000);
        p->group[i][1]->setMask(0x80000000);
        p->group[i][2]->setMask(0x80000000);
        p->group[i][3]->setMask(0x80000000);
        bindTarget(p->optional[0][i], row[33]);
        bindTarget(p->optional[1][i], row[34]);
        bindTarget(p->optional[2][i], row[37]);
        p->state[i] = 0;
        bindTarget(p->optional[3][i], row[39]);
        bindTarget(p->optional[4][i], row[40]);
        p->left[i] = 0;
        p->right[i] = 0;
        p->extra[i] = 0;
        if (!p->mode) {
            Entry *e = FUN_00108124(owners[i], DAT_003a621c);
            if (e) p->left[i] = e->target;
            e = FUN_00108124(owners[i], DAT_003a622c);
            if (e) p->right[i] = e->target;
            p->extra[i] = FUN_00108124(owners[i], DAT_003a6234);
        }
        p->flag[i] = 0;
        p->enabled[i] = 0;
    }
    p->ready = 1;
}
