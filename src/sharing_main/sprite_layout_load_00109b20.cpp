/* HSTMATCH module=hstp_trans_main.prx start=0x00109b20 end=0x0010c004 symbol=FUN_00109b20 lang=c++ data=0x0037f9f8 helpers=FUN_0010532c@0x0010532c-0x00105358 */
/* Reconstruction by an AI agent: port of sprite_layout_load_001041f4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* SpriteNodeList::LoadLayout: reads a layout table (first the texture list, then the sprite nodes with one part per row), builds the widgets that the type column asks for and hangs every node under a common root node. */
#pragma inline_depth(8)
#define MAX_PARTS 512

inline void *operator new(unsigned, void *p) { return p; }

struct Tag {};
struct Alloc {};
struct Table;
struct Widget;
struct SpriteNode;

/* One part of a sprite node, as the layout row gives it. */
struct PartRec {
    const char *name;           /* 0x00 */
    Widget *widget;             /* 0x04 the widget drawn in place of the sprite */
    int texture;                /* 0x08 */
    int sprite;                 /* 0x0c */
    short x0;                   /* 0x10 */
    short y0;                   /* 0x12 */
    short x1;                   /* 0x14 */
    short y1;                   /* 0x16 */
    short unk18;                /* 0x18 */
    unsigned color;             /* 0x1c */
    const char *text;           /* 0x20 */
};

struct TextureEntry {
    const char *name;
    const char *folder;
};

struct Sprite {
    int order;
    short x0;
    short y0;
    short x1;
    short y1;
    char pad0c[0x20 - 0xc];
    Widget *widget;             /* 0x20 */
    short W() const { return x1 - x0; }
    short H() const { return y1 - y0; }
};

struct Texture;

extern "C" {
extern const char DAT_0037f89c[];
extern const char DAT_0037fa34[];
extern const char DAT_0037fa5c[];
extern const char DAT_0037fa68[];
extern const char DAT_0037fa98[];
extern const char DAT_0037faa0[];
extern const char DAT_0037faa8[];
extern const char DAT_0037fab0[];
extern const char DAT_0037fab8[];
extern const char DAT_0037fac0[];
extern const char DAT_0037fac8[];
extern const char DAT_0037fad0[];
extern const char DAT_0037fad8[];
extern const char DAT_0037fae0[];
extern const char DAT_0037fae4[];
extern const char DAT_0037faec[];
extern const char DAT_0037faf4[];
extern const char DAT_0037fafc[];
extern const char DAT_0037fb00[];
extern const char DAT_0037fb04[];
extern const char DAT_0037fb0c[];
extern const char DAT_0037fb14[];
extern const char DAT_0037fb1c[];
extern const char DAT_0037fb24[];
extern const char DAT_0037fb2c[];
extern const char DAT_0037fb50[];
void FUN_00055108(void *, const void *, Tag);
void FUN_0010cdb0(void *, const void *, Tag);
void FUN_0010d16c(void *, const void *, Tag);
void FUN_0010d218(void *, const void *, Tag);
void FUN_0010d340(void *, const void *, Tag);
void FUN_0010cdf4(void *, unsigned);
void FUN_0010d25c(void *, int, Tag);
void FUN_0010d384(void *, int, Tag);
int FUN_00065fa4(Table *);
int FUN_00065fac(Table *, int row);
const char *FUN_000661a8(Table *, int row, int column);
int FUN_00066038(Table *, int row, int column);
static void FUN_0010532c(...) {} /* the empty log function */
extern const char DAT_002d1384[], DAT_002d1350[], DAT_002d1344[];
int FUN_00014934(const char *, const char *);
int FUN_00014a58(const char *, const char *, unsigned);
char *FUN_00014d64(const char *, const char *);
int FUN_0000fe64(int);
int FUN_0000d644(const char *);
char *FUN_000149a8(char *, const char *);
void *FUN_000114c0(void *, int, unsigned);
unsigned FUN_00014a40(const char *);
int FUN_000143b0(char *, const char *, ...);
void FUN_001104b0(const char *, int);
void FUN_0010d394(void *, int); /* the destructor of a PartVec */
}

/* sprite.h, line 1014: this module checks each sprite index. */
#define CHECK_SPRITE \
    do { \
        if (!(sprite_index >= 0 && sprite_index < count)) { \
            FUN_0010532c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); \
            for (;;) {} \
        } \
    } while (0)

/* The growable arrays; each element type has its own copies of the slow paths. */
struct TextureVec {
    TextureEntry *data;
    unsigned size;
    unsigned cap;
    void insert_one(const TextureEntry &x)
    {
        if (size < cap) {
            new (&data[size]) TextureEntry(x);
            size++;
        } else {
            FUN_0010d218(this, &x, Tag());
        }
    }
    void append(const TextureEntry &x) { insert_one(x); }
    void push_back(const TextureEntry &x) { append(x); }
    void shrink(int n, Alloc) { FUN_0010d25c(this, n, Tag()); }
    void destroy_all() { shrink(size, Alloc()); }
    void clear() { destroy_all(); }
};

struct NameVec {
    const char **data;
    unsigned size;
    unsigned cap;
    const char *&back() { return data[size - 1]; }
    void insert_one(const char *const &x, Tag)
    {
        if (size < cap) {
            ++size;
            back() = x;
        } else {
            FUN_00055108(this, &x, Tag());
        }
    }
    void append_pod(const char *const &x) { insert_one(x, Tag()); }
    void append(const char *const &x) { append_pod(x); }
    void push_back(const char *const &x) { append(x); }
    void shrink(int n, Alloc) { size -= n; }
    void destroy_all() { int n = size; shrink(n, Alloc()); }
    void clear() { destroy_all(); }
};

struct PartVec {
    PartRec *data;
    unsigned size;
    unsigned cap;
    PartVec() : data(0), size(0), cap(0) {}
    void insert_one(const PartRec &x)
    {
        if (size < cap) {
            new (&data[size]) PartRec(x);
            size++;
        } else {
            FUN_0010d340(this, &x, Tag());
        }
    }
    void append(const PartRec &x) { insert_one(x); }
    void push_back(const PartRec &x) { append(x); }
    void shrink(int n, Alloc) { FUN_0010d384(this, n, Tag()); }
    void destroy_all() { shrink(size, Alloc()); }
    void clear() { destroy_all(); }
};

struct ImageVec {
    Texture **data;
    unsigned size;
    unsigned cap;
    Texture *&back() { return data[size - 1]; }
    void insert_one(Texture *const &x, Tag)
    {
        if (size < cap) {
            ++size;
            back() = x;
        } else {
            FUN_0010cdb0(this, &x, Tag());
        }
    }
    void append(Texture *const &x) { insert_one(x, Tag()); }
    void push_back(Texture *const &x) { append(x); }
    void reserve(unsigned n)
    {
        if (cap < n)
            FUN_0010cdf4(this, n);
    }
    Texture *&At(unsigned i) { return data[i]; }
};

struct SpriteVec {
    Sprite **data;
    int count;
    int cap;
    Sprite *&Item(unsigned i) { return data[i]; }
    Sprite *At(int sprite_index)
    {
        CHECK_SPRITE;
        return Item(sprite_index);
    }
};

template <class T> struct NodeIt {
    T *p_;
    NodeIt(T *p) : p_(p) {}
    T &operator*() const { return *p_; }
    NodeIt &operator++() { ++p_; return *this; }
};
template <class T> inline bool operator==(const NodeIt<T> &a, const NodeIt<T> &b) { return a.p_ == b.p_; }
template <class T> inline bool operator!=(const NodeIt<T> &a, const NodeIt<T> &b) { return !(a == b); }

template <class R, class T> struct MemFun {
    R (T::*pm_)();
    explicit MemFun(R (T::*pm)()) : pm_(pm) {}
    R operator()(T *p) const { return (p->*pm_)(); }
};
template <class R, class T> inline MemFun<R, T> mem_fun(R (T::*pm)()) { return MemFun<R, T>(pm); }

template <class I, class F> inline F for_each(I first, I last, F f)
{
    for (; first != last; ++first)
        f(*first);
    return f;
}

struct NodeVec {
    SpriteNode **data;
    unsigned size;
    unsigned cap;
    SpriteNode *&back() { return data[size - 1]; }
    void insert_one(SpriteNode *const &x, Tag)
    {
        if (size < cap) {
            ++size;
            back() = x;
        } else {
            FUN_0010d16c(this, &x, Tag());
        }
    }
    void append(SpriteNode *const &x) { insert_one(x, Tag()); }
    void push_back(SpriteNode *const &x) { append(x); }
    NodeIt<SpriteNode *> begin() { return NodeIt<SpriteNode *>(data); }
    NodeIt<SpriteNode *> end() { return NodeIt<SpriteNode *>(data + size); }
};

struct SpriteNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void AddSprite(int texture, int sprite, short x0, short y0, short x1, short y1, short unk18,
                           unsigned color, const char *name, Widget *widget, const char *text);
    void f_00108558();

    ImageVec images;            /* 0x04 */
    SpriteVec sprites;          /* 0x10 */
    char pad1c[0x60 - 0x1c];
    float x;                    /* 0x60 */
    float y;                    /* 0x64 */
    char pad68[0x70 - 0x68];
    SpriteNode *parent;         /* 0x70 */
    int index;                  /* 0x74 */

    ImageVec &GetImages() { return images; }
    /* Takes over the images of another node. */
    void SetImages(ImageVec &from, const unsigned &size)
    {
        if (images.size == 0)
            images.reserve(size);
        for (int i = 0; i < (int)size; i++) {
            Texture *image = from.At(i);
            images.push_back(image);
        }
    }
};

/* A sprite node with behaviour of its own; the tail differs per kind. */
struct Widget : SpriteNode {
    char pad78[0xd8 - 0x78];
    int shown;                  /* 0xd8 cursor: visible */
    char paddc[0x114 - 0xdc];
    unsigned char animated;     /* 0x114 cursor */
    char pad115[3];
    int align;                  /* 0x118 number: 0 right, 1 centre, 2 left */
};

extern "C" {
void FUN_00107008(SpriteNode *, const PartRec *, int count); /* adds the parts of a node */
void FUN_00106b90(SpriteNode *, int, TextureEntry *, int count, int arg);
void FUN_00110e2c(Widget *, const PartRec *);
void FUN_0011185c(Widget *, int mode, int flag);
void FUN_00111944(Widget *, short x, short y, int flag, unsigned char c, int mode);
void FUN_00110c70(Widget *, const PartRec *);
void FUN_0011340c(Widget *, const PartRec *, int count);
void FUN_00113c40(Widget *, const PartRec *);
void FUN_00113ef0(Widget *, const PartRec *, int count);
void FUN_001140fc(Widget *, const PartRec *);
void FUN_0011429c(Widget *, const PartRec *);
void FUN_00114f88(Widget *, const PartRec *, int number, bool flag);
void FUN_00116cfc(Widget *, const PartRec *, int count);
void FUN_00116d04(Widget *, const PartRec *, int count);
}

struct SpriteNodeList;
extern "C" {
void FUN_00108f54(SpriteNodeList *, bool);
void FUN_001098a0(SpriteNodeList *);
}

struct SpriteNodeList {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual SpriteNode *CreateNode(const char *name, bool *more);
    virtual Widget *CreateWidget(int kind, const char *name);

    NodeVec nodes;              /* 0x04 */
    NodeVec draw_nodes;         /* 0x10 */
    Table *table;               /* 0x1c */
    int unk20;                  /* 0x20 */
    bool loaded;                /* 0x24 */
    TextureVec textures;        /* 0x28 */
    NameVec names;              /* 0x34 */

    const char *Text(int row, int column) { return FUN_000661a8(table, row, column); }
    int Int(int row, int column) { return FUN_00066038(table, row, column); }
    int Columns(int row) { return FUN_00065fac(table, row); }
    const char *Folder(int row)
    {
        const char *text;
        if (Columns(row) < 2)
            text = 0;
        else if ((text = Text(row, 1))[0] == '(')
            text = DAT_0037f89c;
        return text;
    }
    void AddNode(SpriteNode *node)
    {
        node->index = nodes.size;
        nodes.push_back(node);
        draw_nodes.push_back(node);
    }
    void UpdateNodes() { for_each(nodes.begin(), nodes.end(), mem_fun(&SpriteNode::f_00108558)); }
};

static inline unsigned Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return r | (g << 8 | (a << 24 | b << 16));
}

static inline unsigned Color3(unsigned char r, unsigned char g, unsigned char b)
{
    return r | ((b << 16 | 0x80000000) | g << 8);
}

/* The number that follows a word of `n` letters, with one character between them or none. */
#define TAIL(text, n) (FUN_0000fe64((text)[n]) ? (text) + (n) : (text) + (n) + 1)

extern "C" void FUN_00109b20(SpriteNodeList *self, const char *path, int arg)
{
    int rows;
    if ((rows = FUN_00065fa4(self->table)) <= 0) {
        FUN_0010532c(DAT_0037fa34, path);
        return;
    }
    int row = 0;
    if (FUN_00014934(DAT_0037fa5c, self->Text(row, 0)) != 0) {
        FUN_0010532c(DAT_0037fa68, path);
        return;
    }
    row++;
    self->textures.clear();
    self->names.clear();
    bool more;
    const char *cell = self->Text(row, 0);
    const char *folder = self->Folder(row);
    TextureEntry entry;
    while (cell[0] != '#') {
        entry.name = cell;
        entry.folder = folder;
        self->textures.push_back(entry);
        self->names.push_back(cell);
        row++;
        cell = self->Text(row, 0);
        folder = self->Folder(row);
    }

    int texture_count = self->textures.size;
    more = false;
    SpriteNode *root = self->CreateNode(DAT_0037fa98, &more);
    FUN_00106b90(root, self->unk20, self->textures.data, texture_count, arg);
    self->AddNode(root);

    int head_row = row;
    const char *text = self->Text(row, 0) + 1;
    const char *name = text;
    row++;
    text = self->Text(row, 0);
    const char *line = text;
    PartRec recs[MAX_PARTS];
    PartVec parts;
    int count = 0;
    SpriteNode *node = self->CreateNode(name, &more);
    node->parent = root;
    node->index = self->nodes.size;
    Widget *cursor = 0;
    unsigned &image_count = root->images.size;
    ImageVec &images = root->GetImages();
    for (;;) {
        do {
            const char *label = self->Text(row, 0);
            const char *type = self->Text(row, 1);

            recs[count].name = label;
            recs[count].widget = 0;
            recs[count].texture = FUN_00066038(self->table, row, 2);
            recs[count].sprite = FUN_00066038(self->table, row, 3);
            recs[count].x0 = FUN_00066038(self->table, row, 4);
            recs[count].y0 = FUN_00066038(self->table, row, 5);
            recs[count].x1 = FUN_00066038(self->table, row, 6);
            recs[count].y1 = FUN_00066038(self->table, row, 7);
            recs[count].unk18 = -1;
            int r = self->Int(row, 8);
            int g = self->Int(row, 9);
            int b = self->Int(row, 10);
            int a = self->Int(row, 11);
            recs[count].color = Color(r, g, b, a);
            if (self->Columns(row) >= 13 && self->Text(row, 12) != 0)
                recs[count].text = self->Text(row, 12);
            else
                recs[count].text = DAT_0037f89c;
            row++;

            if (FUN_00014934(type, DAT_0037faa0) == 0 || type[0] == 0) {
                count++;
            } else if (FUN_00014934(type, DAT_0037faa8) == 0) {
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014934(type, DAT_0037fab0) == 0) {
                recs[count].sprite = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_0037fab8, 4) == 0) {
                int mode = 0;
                if (type[4] == '_')
                    mode = type[5] == 'u' ? 1 : 2;
                if (cursor == 0) {
                    cursor = self->CreateWidget(0, label);
                    cursor->SetImages(images, image_count);
                    FUN_00110e2c(cursor, &recs[count]);
                    FUN_0011185c(cursor, mode, 1);
                    cursor->shown = 1;
                    cursor->animated = 1;
                    FUN_00111944(cursor, recs[count].x0, recs[count].y0, 1, 0, mode);
                    cursor->parent = node;
                    recs[count].widget = cursor;
                    recs[count].texture = -1;
                    count++;
                } else {
                    FUN_00111944(cursor, recs[count].x0, recs[count].y0, 0, 0, mode);
                }
            } else if (FUN_00014934(type, DAT_0037fac0) == 0) {
                Widget *widget = self->CreateWidget(1, label);
                widget->SetImages(images, image_count);
                FUN_00110c70(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_0037fac8, 4) == 0) {
                if (FUN_00014d64(type, DAT_0037fad0) == 0) {
                    int n;
                    if (FUN_0000fe64(type[4]))
                        n = FUN_0000d644(type + 4);
                    else
                        n = FUN_0000d644(type + 5);
                    Widget *widget = self->CreateWidget(2, label);
                    widget->SetImages(images, image_count);
                    FUN_0011340c(widget, &recs[count], n);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                } else if (recs[count].texture >= texture_count) {
                    int n = (FUN_0000fe64(type[4]) ? FUN_0000d644(type + 4) : FUN_0000d644(type + 5));
                    const char *word = FUN_00014d64(type, DAT_0037fab8);
                    if (word != 0) {
                        int mode = 0;
                        if (word[4] == '_')
                            mode = word[5] == 'u' ? 1 : 2;
                        int dx = 0;
                        int dy = 0;
                        int x = recs[count].x0;
                        int y = recs[count].y0;
                        int w = recs[count].x1 - x;
                        int h = recs[count].y1 - y;
                        if (w >= h)
                            dx = w / n;
                        else
                            dy = h / n;
                        for (int i = 0; i < n; i++) {
                            if (cursor == 0) {
                                cursor = self->CreateWidget(0, label);
                                cursor->SetImages(images, image_count);
                                FUN_00110e2c(cursor, &parts.data[1]);
                                FUN_0011185c(cursor, mode, 1);
                                cursor->shown = 1;
                                cursor->animated = 1;
                                FUN_00111944(cursor, x + dx * i - cursor->sprites.data[0]->W() / 2, y + dy * i, 1, 0, mode);
                                cursor->parent = node;
                                recs[count].widget = cursor;
                                recs[count].texture = -1;
                                count++;
                            } else {
                                FUN_00111944(cursor, x + dx * i - cursor->sprites.data[0]->W() / 2, y + dy * i, 0, 0, mode);
                            }
                        }
                    }
                } else {
                    parts.push_back(recs[count]);
                    if (parts.size >= 2) {
                        int n;
                        if (FUN_0000fe64(type[4]))
                            n = FUN_0000d644(type + 4);
                        else
                            n = FUN_0000d644(type + 5);
                        Widget *widget = self->CreateWidget(2, label);
                        widget->SetImages(images, image_count);
                        FUN_0011340c(widget, parts.data, n);
                        widget->parent = node;
                        recs[count].widget = widget;
                        recs[count].texture = -1;
                        count++;
                        const char *word = FUN_00014d64(type, DAT_0037fab8);
                        if (word != 0) {
                            int mode = 0;
                            if (word[4] == '_')
                                mode = word[5] == 'u' ? 1 : 2;
                            for (int i = 0; i < n; i++) {
                                if (cursor == 0) {
                                    cursor = self->CreateWidget(0, label);
                                    cursor->SetImages(images, image_count);
                                    FUN_00110e2c(cursor, &parts.data[1]);
                                    FUN_0011185c(cursor, mode, 1);
                                    cursor->shown = 1;
                                    cursor->animated = 1;
                                    FUN_00111944(cursor, (widget->x + widget->sprites.At(i)->x0 - cursor->sprites.data[0]->W()), (widget->y + widget->sprites.At(i)->y0 - cursor->sprites.data[0]->H() / 2), 1, 0, mode);
                                    cursor->parent = node;
                                    widget->sprites.At(i)->widget = cursor;
                                } else {
                                    FUN_00111944(cursor, (widget->x + widget->sprites.At(i)->x0 - cursor->sprites.data[0]->W()), (widget->y + widget->sprites.At(i)->y0 - cursor->sprites.data[0]->H() / 2), 0, 0, mode);
                                }
                            }
                        }
                        parts.clear();
                    }
                }
            } else if (FUN_00014a58(type, DAT_0037fad8, 4) == 0) {
                char text[64];
                char value[4][16];
                FUN_000149a8(text, TAIL(type, 4));
                FUN_000114c0(value, 0, sizeof(value));
                int k = 0;
                int j = 0;
                for (unsigned i = 0; i < FUN_00014a40(text); i++) {
                    if (FUN_0000fe64(text[i]) && j < 16) {
                        value[k][j++] = text[i];
                    } else {
                        value[k++][j] = 0;
                        j = 0;
                        if (k >= 4)
                            break;
                    }
                }
                int red = (FUN_0000d644(value[0]) + 1) / 2;
                int green = (FUN_0000d644(value[1]) + 1) / 2;
                int blue = (FUN_0000d644(value[2]) + 1) / 2;
                int alpha = (FUN_0000d644(value[3]) + 1) / 2;
                recs[count].color = Color(red, green, blue, alpha);
                count++;
            } else if (FUN_00014a58(type, DAT_0037fae0, 3) == 0) {
                char text[64];
                char value[3][16];
                FUN_000149a8(text, TAIL(type, 3));
                FUN_000114c0(value, 0, sizeof(value));
                int k = 0;
                int j = 0;
                for (unsigned i = 0; i < FUN_00014a40(text); i++) {
                    if (FUN_0000fe64(text[i]) && j < 16) {
                        value[k][j++] = text[i];
                    } else {
                        value[k++][j] = 0;
                        j = 0;
                        if (k >= 3)
                            break;
                    }
                }
                int red = (FUN_0000d644(value[0]) + 1) / 2;
                int green = (FUN_0000d644(value[1]) + 1) / 2;
                int blue = (FUN_0000d644(value[2]) + 1) / 2;
                recs[count].color = Color3(red, green, blue);
                count++;
            } else if (FUN_00014934(type, DAT_0037fae4) == 0) {
                Widget *widget = self->CreateWidget(3, label);
                FUN_00113c40(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_0037faec, 4) == 0) {
                unsigned need = 2;
                if (FUN_00014a58(type + 4, DAT_0037faf4, 4) == 0)
                    need = 5;
                else if (FUN_00014a58(type + 4, DAT_0037fafc, 3) == 0)
                    need = 3;
                else if (FUN_00014a58(type + 4, DAT_0037fb00, 3) == 0)
                    need = 3;
                parts.push_back(recs[count]);
                if (parts.size >= need) {
                    int &sprite = parts.data[0].sprite;
                    if (sprite == 26)
                        sprite = 27;
                    else if (sprite == 27)
                        sprite = 26;
                    Widget *widget = self->CreateWidget(4, label);
                    widget->SetImages(images, image_count);
                    FUN_00113ef0(widget, parts.data, need);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_0037fb04, 5) == 0) {
                Widget *widget = self->CreateWidget(5, label);
                widget->SetImages(images, image_count);
                FUN_001140fc(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014934(type, DAT_0037fb0c) == 0) {
                parts.push_back(recs[count]);
                if (parts.size >= 8) {
                    Widget *widget = self->CreateWidget(6, label);
                    widget->SetImages(images, image_count);
                    FUN_0011429c(widget, parts.data);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_0037fb14, 4) == 0) {
                int number;
                bool title;
                if (FUN_0000fe64(type[4])) {
                    number = type[4] - '0';
                    title = type[5] == 't';
                } else {
                    number = type[5] - '0';
                    title = type[6] == 't';
                }
                Widget *widget = self->CreateWidget(7, label);
                widget->SetImages(images, image_count);
                FUN_00114f88(widget, &recs[count], number, title);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_0037fb1c, 5) == 0) {
                int need = FUN_0000d644(type + 7);
                parts.push_back(recs[count]);
                if (parts.size >= need) {
                    Widget *widget = self->CreateWidget(8, label);
                    widget->SetImages(images, image_count);
                    FUN_00116cfc(widget, parts.data, need);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_0037fb24, 5) == 0) {
                int digits;
                int align = 0;
                if (FUN_0000fe64(type[5])) {
                    if (type[5] == '1' && type[6] == '0') {
                        digits = 10;
                        switch (type[7]) {
                        case 'l':
                            align = 2;
                            break;
                        case 'r':
                            align = 0;
                            break;
                        case 'c':
                            align = 1;
                            break;
                        }
                    } else {
                        digits = type[5] - '0';
                        switch (type[6]) {
                        case 'l':
                            align = 2;
                            break;
                        case 'r':
                            align = 0;
                            break;
                        case 'c':
                            align = 1;
                            break;
                        }
                    }
                } else {
                    digits = 10;
                }
                Widget *widget = self->CreateWidget(9, label);
                widget->SetImages(images, image_count);
                FUN_00116d04(widget, &recs[count], digits);
                widget->align = align;
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else {
                char message[128];
                FUN_000143b0(message, DAT_0037fb2c, type);
                FUN_001104b0(message, 0);
            }
        } while (row < rows && (line = self->Text(row, 0))[0] != '#');

        node->SetImages(images, image_count);
        FUN_00107008(node, recs, count);
        node->parent = root;
        self->AddNode(node);
        count = 0;
        if (more) {
            row = head_row;
            line = self->Text(row, 0);
        }
        head_row = row;
        row++;
        if (row >= rows)
            break;
        name = line + 1;
        node = self->CreateNode(name, &more);
        node->index = self->nodes.size;
    }
    self->UpdateNodes();
    FUN_00108f54(self, false);
    self->loaded = true;
    FUN_0010532c(DAT_0037fb50, path, self->nodes.size);
    FUN_001098a0(self);
    FUN_0010d394(&parts, 0);
}
