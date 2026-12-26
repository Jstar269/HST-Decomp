/* HSTMATCH module=EBOOT.BIN start=0x001041f4 end=0x00106634 symbol=FUN_001041f4 lang=c++ data=0x002d8c24 helpers=FUN_001006b0@0x001006b0-0x001006dc */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_002d8ab4[];
extern const char DAT_002d8ad0[];
extern const char DAT_002d8c60[];
extern const char DAT_002d8c88[];
extern const char DAT_002d8c94[];
extern const char DAT_002d8cc4[];
extern const char DAT_002d8ccc[];
extern const char DAT_002d8cd4[];
extern const char DAT_002d8cdc[];
extern const char DAT_002d8ce4[];
extern const char DAT_002d8cec[];
extern const char DAT_002d8cf4[];
extern const char DAT_002d8cfc[];
extern const char DAT_002d8d04[];
extern const char DAT_002d8d0c[];
extern const char DAT_002d8d10[];
extern const char DAT_002d8d18[];
extern const char DAT_002d8d20[];
extern const char DAT_002d8d28[];
extern const char DAT_002d8d2c[];
extern const char DAT_002d8d30[];
extern const char DAT_002d8d38[];
extern const char DAT_002d8d40[];
extern const char DAT_002d8d48[];
extern const char DAT_002d8d50[];
extern const char DAT_002d8d58[];
extern const char DAT_002d8d7c[];
void FUN_000545bc(void *, const void *, Tag);
void FUN_00106ff0(void *, const void *, Tag);
void FUN_001073ac(void *, const void *, Tag);
void FUN_00107458(void *, const void *, Tag);
void FUN_00107580(void *, const void *, Tag);
void FUN_00107034(void *, unsigned);
void FUN_00107174(void *, unsigned);
void FUN_0010749c(void *, int, Tag);
void FUN_001075c4(void *, int, Tag);
int FUN_000650e0(Table *);
int FUN_000650e8(Table *, int row);
const char *FUN_0006517c(Table *, int row, int column);
int FUN_00065104(Table *, int row, int column);
static void FUN_001006b0(...) {} /* the empty log function */
int FUN_00014934(const char *, const char *);
int FUN_00014a58(const char *, const char *, unsigned);
char *FUN_00014d64(const char *, const char *);
int FUN_0000fe64(int);
int FUN_0000d62c(const char *);
char *FUN_000149a8(char *, const char *);
void *FUN_000114c0(void *, int, unsigned);
unsigned FUN_00014a40(const char *);
int FUN_000143b0(char *, const char *, ...);
void FUN_0010a6f0(const char *, int);
void FUN_001075d4(void *, int); /* the destructor of a PartVec */
}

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
            FUN_00107458(this, &x, Tag());
        }
    }
    void append(const TextureEntry &x) { insert_one(x); }
    void push_back(const TextureEntry &x) { append(x); }
    void shrink(int n, Alloc) { FUN_0010749c(this, n, Tag()); }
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
            FUN_000545bc(this, &x, Tag());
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
            FUN_00107580(this, &x, Tag());
        }
    }
    void append(const PartRec &x) { insert_one(x); }
    void push_back(const PartRec &x) { append(x); }
    void shrink(int n, Alloc) { FUN_001075c4(this, n, Tag()); }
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
            FUN_00106ff0(this, &x, Tag());
        }
    }
    void append(Texture *const &x) { insert_one(x, Tag()); }
    void push_back(Texture *const &x) { append(x); }
    void reserve(unsigned n)
    {
        if (cap < n)
            FUN_00107034(this, n);
    }
    Texture *&At(unsigned i) { return data[i]; }
};

struct SpriteVec {
    Sprite **data;
    unsigned size;
    unsigned cap;
    Sprite *&At(unsigned i) { return data[i]; }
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
            FUN_001073ac(this, &x, Tag());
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
    void f_00102c54();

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
    void ReserveSprites(unsigned n)
    {
        if (sprites.size == 0 && sprites.cap < n)
            FUN_00107174(&sprites, n);
    }
    void AddPart(int texture, int sprite, short x0, short y0, short x1, short y1, short unk18,
                 unsigned color, const char *name, Widget *widget, const char *text)
    {
        if (images.size == 0)
            FUN_001006b0(DAT_002d8ab4);
        AddSprite(texture, sprite, x0, y0, x1, y1, unk18, color, name, widget, text);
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
void FUN_00101220(SpriteNode *, int, TextureEntry *, int count, int arg);
void FUN_0010b06c(Widget *, const PartRec *);
void FUN_0010b684(Widget *, int mode, int flag);
void FUN_0010b76c(Widget *, short x, short y, int flag, unsigned char c, int mode);
void FUN_0010aeb0(Widget *, const PartRec *);
void FUN_0010cf4c(Widget *, const PartRec *, int count);
void FUN_0010d698(Widget *, const PartRec *);
void FUN_0010d948(Widget *, const PartRec *, int count);
void FUN_0010db54(Widget *, const PartRec *);
void FUN_0010dcf4(Widget *, const PartRec *);
void FUN_0010e3b8(Widget *, const PartRec *, int number, bool flag);
void FUN_0010f38c(Widget *, const PartRec *, int count);
void FUN_0010f394(Widget *, const PartRec *, int count);
}

struct SpriteNodeList;
extern "C" {
void FUN_00103628(SpriteNodeList *, bool);
void FUN_00103f74(SpriteNodeList *);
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

    const char *Text(int row, int column) { return FUN_0006517c(table, row, column); }
    int Int(int row, int column) { return FUN_00065104(table, row, column); }
    int Columns(int row) { return FUN_000650e8(table, row); }
    const char *Folder(int row)
    {
        const char *text;
        if (Columns(row) < 2)
            text = 0;
        else if ((text = Text(row, 1))[0] == '(')
            text = DAT_002d8ad0;
        return text;
    }
    void AddNode(SpriteNode *node)
    {
        node->index = nodes.size;
        nodes.push_back(node);
        draw_nodes.push_back(node);
    }
    void UpdateNodes() { for_each(nodes.begin(), nodes.end(), mem_fun(&SpriteNode::f_00102c54)); }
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

extern "C" void FUN_001041f4(SpriteNodeList *self, const char *path, int arg)
{
    int rows;
    if ((rows = FUN_000650e0(self->table)) <= 0) {
        FUN_001006b0(DAT_002d8c60, path);
        return;
    }
    int row = 0;
    if (FUN_00014934(DAT_002d8c88, self->Text(row, 0)) != 0) {
        FUN_001006b0(DAT_002d8c94, path);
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
    SpriteNode *root = self->CreateNode(DAT_002d8cc4, &more);
    FUN_00101220(root, self->unk20, self->textures.data, texture_count, arg);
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
            recs[count].texture = FUN_00065104(self->table, row, 2);
            recs[count].sprite = FUN_00065104(self->table, row, 3);
            recs[count].x0 = FUN_00065104(self->table, row, 4);
            recs[count].y0 = FUN_00065104(self->table, row, 5);
            recs[count].x1 = FUN_00065104(self->table, row, 6);
            recs[count].y1 = FUN_00065104(self->table, row, 7);
            recs[count].unk18 = -1;
            int r = self->Int(row, 8);
            int g = self->Int(row, 9);
            int b = self->Int(row, 10);
            int a = self->Int(row, 11);
            recs[count].color = Color(r, g, b, a);
            if (self->Columns(row) >= 13 && self->Text(row, 12) != 0)
                recs[count].text = self->Text(row, 12);
            else
                recs[count].text = DAT_002d8ad0;
            row++;

            if (FUN_00014934(type, DAT_002d8ccc) == 0 || type[0] == 0) {
                count++;
            } else if (FUN_00014934(type, DAT_002d8cd4) == 0) {
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014934(type, DAT_002d8cdc) == 0) {
                recs[count].sprite = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_002d8ce4, 4) == 0) {
                int mode = 0;
                if (type[4] == '_')
                    mode = type[5] == 'u' ? 1 : 2;
                if (cursor == 0) {
                    cursor = self->CreateWidget(0, label);
                    cursor->SetImages(images, image_count);
                    FUN_0010b06c(cursor, &recs[count]);
                    FUN_0010b684(cursor, mode, 1);
                    cursor->shown = 1;
                    cursor->animated = 1;
                    FUN_0010b76c(cursor, recs[count].x0, recs[count].y0, 1, 0, mode);
                    cursor->parent = node;
                    recs[count].widget = cursor;
                    recs[count].texture = -1;
                    count++;
                } else {
                    FUN_0010b76c(cursor, recs[count].x0, recs[count].y0, 0, 0, mode);
                }
            } else if (FUN_00014934(type, DAT_002d8cec) == 0) {
                Widget *widget = self->CreateWidget(1, label);
                widget->SetImages(images, image_count);
                FUN_0010aeb0(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_002d8cf4, 4) == 0) {
                if (FUN_00014d64(type, DAT_002d8cfc) == 0) {
                    int n;
                    if (FUN_0000fe64(type[4]))
                        n = FUN_0000d62c(type + 4);
                    else
                        n = FUN_0000d62c(type + 5);
                    Widget *widget = self->CreateWidget(2, label);
                    widget->SetImages(images, image_count);
                    FUN_0010cf4c(widget, &recs[count], n);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                } else if (recs[count].texture >= texture_count) {
                    int n = (FUN_0000fe64(type[4]) ? FUN_0000d62c(type + 4) : FUN_0000d62c(type + 5));
                    const char *word = FUN_00014d64(type, DAT_002d8ce4);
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
                                FUN_0010b06c(cursor, &parts.data[1]);
                                FUN_0010b684(cursor, mode, 1);
                                cursor->shown = 1;
                                cursor->animated = 1;
                                FUN_0010b76c(cursor, x + dx * i - cursor->sprites.data[0]->W() / 2, y + dy * i, 1, 0, mode);
                                cursor->parent = node;
                                recs[count].widget = cursor;
                                recs[count].texture = -1;
                                count++;
                            } else {
                                FUN_0010b76c(cursor, x + dx * i - cursor->sprites.data[0]->W() / 2, y + dy * i, 0, 0, mode);
                            }
                        }
                    }
                } else {
                    parts.push_back(recs[count]);
                    if (parts.size >= 2) {
                        int n;
                        if (FUN_0000fe64(type[4]))
                            n = FUN_0000d62c(type + 4);
                        else
                            n = FUN_0000d62c(type + 5);
                        Widget *widget = self->CreateWidget(2, label);
                        widget->SetImages(images, image_count);
                        FUN_0010cf4c(widget, parts.data, n);
                        widget->parent = node;
                        recs[count].widget = widget;
                        recs[count].texture = -1;
                        count++;
                        const char *word = FUN_00014d64(type, DAT_002d8ce4);
                        if (word != 0) {
                            int mode = 0;
                            if (word[4] == '_')
                                mode = word[5] == 'u' ? 1 : 2;
                            for (int i = 0; i < n; i++) {
                                if (cursor == 0) {
                                    cursor = self->CreateWidget(0, label);
                                    cursor->SetImages(images, image_count);
                                    FUN_0010b06c(cursor, &parts.data[1]);
                                    FUN_0010b684(cursor, mode, 1);
                                    cursor->shown = 1;
                                    cursor->animated = 1;
                                    FUN_0010b76c(cursor, (widget->x + widget->sprites.At(i)->x0 - cursor->sprites.data[0]->W()), (widget->y + widget->sprites.At(i)->y0 - cursor->sprites.data[0]->H() / 2), 1, 0, mode);
                                    cursor->parent = node;
                                    widget->sprites.At(i)->widget = cursor;
                                } else {
                                    FUN_0010b76c(cursor, (widget->x + widget->sprites.At(i)->x0 - cursor->sprites.data[0]->W()), (widget->y + widget->sprites.At(i)->y0 - cursor->sprites.data[0]->H() / 2), 0, 0, mode);
                                }
                            }
                        }
                        parts.clear();
                    }
                }
            } else if (FUN_00014a58(type, DAT_002d8d04, 4) == 0) {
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
                int red = (FUN_0000d62c(value[0]) + 1) / 2;
                int green = (FUN_0000d62c(value[1]) + 1) / 2;
                int blue = (FUN_0000d62c(value[2]) + 1) / 2;
                int alpha = (FUN_0000d62c(value[3]) + 1) / 2;
                recs[count].color = Color(red, green, blue, alpha);
                count++;
            } else if (FUN_00014a58(type, DAT_002d8d0c, 3) == 0) {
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
                int red = (FUN_0000d62c(value[0]) + 1) / 2;
                int green = (FUN_0000d62c(value[1]) + 1) / 2;
                int blue = (FUN_0000d62c(value[2]) + 1) / 2;
                recs[count].color = Color3(red, green, blue);
                count++;
            } else if (FUN_00014934(type, DAT_002d8d10) == 0) {
                Widget *widget = self->CreateWidget(3, label);
                FUN_0010d698(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_002d8d18, 4) == 0) {
                unsigned need = 2;
                if (FUN_00014a58(type + 4, DAT_002d8d20, 4) == 0)
                    need = 5;
                else if (FUN_00014a58(type + 4, DAT_002d8d28, 3) == 0)
                    need = 3;
                else if (FUN_00014a58(type + 4, DAT_002d8d2c, 3) == 0)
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
                    FUN_0010d948(widget, parts.data, need);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_002d8d30, 5) == 0) {
                Widget *widget = self->CreateWidget(5, label);
                widget->SetImages(images, image_count);
                FUN_0010db54(widget, &recs[count]);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014934(type, DAT_002d8d38) == 0) {
                parts.push_back(recs[count]);
                if (parts.size >= 8) {
                    Widget *widget = self->CreateWidget(6, label);
                    widget->SetImages(images, image_count);
                    FUN_0010dcf4(widget, parts.data);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_002d8d40, 4) == 0) {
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
                FUN_0010e3b8(widget, &recs[count], number, title);
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else if (FUN_00014a58(type, DAT_002d8d48, 5) == 0) {
                int need = FUN_0000d62c(type + 7);
                parts.push_back(recs[count]);
                if (parts.size >= need) {
                    Widget *widget = self->CreateWidget(8, label);
                    widget->SetImages(images, image_count);
                    FUN_0010f38c(widget, parts.data, need);
                    widget->parent = node;
                    recs[count].widget = widget;
                    recs[count].texture = -1;
                    count++;
                    parts.clear();
                }
            } else if (FUN_00014a58(type, DAT_002d8d50, 5) == 0) {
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
                FUN_0010f394(widget, &recs[count], digits);
                widget->align = align;
                widget->parent = node;
                recs[count].widget = widget;
                recs[count].texture = -1;
                count++;
            } else {
                char message[128];
                FUN_000143b0(message, DAT_002d8d58, type);
                FUN_0010a6f0(message, 0);
            }
        } while (row < rows && (line = self->Text(row, 0))[0] != '#');

        node->SetImages(images, image_count);
        node->ReserveSprites(count);
        for (int i = 0; i < count; i++) {
            const PartRec &part = recs[i];
            node->AddPart(part.texture, part.sprite, part.x0, part.y0, part.x1, part.y1, part.unk18,
                          part.color, part.name, part.widget, part.text);
        }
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
    FUN_00103628(self, false);
    self->loaded = true;
    FUN_001006b0(DAT_002d8d7c, path, self->nodes.size);
    FUN_00103f74(self);
    FUN_001075d4(&parts, 0);
}
