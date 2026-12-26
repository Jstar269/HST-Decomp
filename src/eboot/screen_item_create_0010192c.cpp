/* HSTMATCH module=EBOOT.BIN start=0x0010192c end=0x00101c18 symbol=FUN_0010192c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14); exact match verified; names and types await human review. */
/* Creates one screen item, attaches its texture and parent, sets the option bits named in the option string and appends it to the item list. */
struct Tag {};

struct Child {
    virtual void s0();
    virtual void s1(int on);
    virtual void s2(int on);
    virtual void s3();
    virtual void s4(unsigned color);
};

struct Item {
    unsigned color;             /* 0x00 */
    short x0, y0, x1, y1, z;    /* 0x04 */
    unsigned short flags;       /* 0x0e */
    int unk10;
    int unk14;
    int unk18;
    void *texture;              /* 0x1c */
    Child *child;               /* 0x20 */
    int frame;                  /* 0x24 */
    int base_frame;             /* 0x28 */

    void SetHidden(int on)
    {
        if (on) flags |= 1; else flags &= ~1;
        if (child != 0) child->s1(on);
    }
    void SetLocked(int on)
    {
        if (on) flags |= 2; else flags &= ~2;
        if (child != 0) child->s2(on);
    }
    void SetFrame(int n) { frame = n; base_frame = n; }
    void SetColor(unsigned c)
    {
        color = c;
        if (child != 0) child->s4(c);
    }
};

struct ItemVec {
    Item **data;
    unsigned size;
    unsigned cap;
    Item *&at(unsigned i) { return data[i]; }
    Item *&back() { return at(size - 1); }
    void push_back(Item *const &x, Tag);
};

struct ItemList {
    int unk00;
    void **textures;            /* 0x04 */
    int ready;                  /* 0x08 */
    int unk0c;
    ItemVec items;              /* 0x10 */
    unsigned char dirty;        /* 0x1c */
    void *Texture(int i) const { return i < 0 ? 0 : textures[i]; }
};

extern "C" {
extern char DAT_002d8ab4[];
extern char DAT_002d8ad4[];
extern char DAT_002d8ad8[];
extern char DAT_002d8adc[];
extern char DAT_002d8ae8[];
extern char DAT_002d8af0[];
void *FUN_00000bcc(int size);
int FUN_00014a40(const char *s);
char *FUN_00014d64(const char *s, const char *word);
void FUN_001006b0(const char *);
void FUN_00107130(ItemVec *, Item *const *, Tag);
}

inline void ItemVec::push_back(Item *const &x, Tag)
{
    if (size < cap) {
        ++size;
        back() = x;
    } else {
        FUN_00107130(this, &x, Tag());
    }
}

extern "C" Item *FUN_0010192c(ItemList *self, int texture, int frame, short x0, short y0, short x1, short y1, short z,
                              unsigned color, int unk10, Child *child, const char *options)
{
    if (self->ready == 0) {
        FUN_001006b0(DAT_002d8ab4);
    }
    Item *item = (Item *)FUN_00000bcc(sizeof(Item));
    item->x0 = x0;
    item->y0 = y0;
    item->x1 = x1;
    item->y1 = y1;
    item->z = z;
    item->flags = 0;
    item->child = child;
    item->unk10 = unk10;
    item->unk14 = 0;
    item->unk18 = 0;
    item->texture = texture < 0 ? 0 : self->textures[texture];
    item->SetHidden(0);
    item->SetLocked(0);
    item->SetFrame(frame);
    item->SetColor(color);
    if (options != 0 && FUN_00014a40(options) != 0) {
        for (int i = 0; i < 2; i++) {
            if (FUN_00014d64(options, DAT_002d8ad4) != 0) {
                item->flags |= 0x800;
            } else if (FUN_00014d64(options, DAT_002d8ad8) != 0) {
                item->flags |= 0x1000;
            }
            if (FUN_00014d64(options, DAT_002d8adc) != 0) {
                item->flags |= 0x2000;
            } else if (FUN_00014d64(options, DAT_002d8ae8) != 0) {
                item->flags |= 0x4000;
            } else if (FUN_00014d64(options, DAT_002d8af0) != 0) {
                item->flags |= 0x8000;
            }
        }
    }
    self->items.push_back(item, Tag());
    self->dirty = 1;
    return item;
}
