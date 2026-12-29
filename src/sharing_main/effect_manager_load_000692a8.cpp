/* HSTMATCH module=hstp_trans_main.prx start=0x000692a8 end=0x00069ea8 symbol=FUN_000692a8 lang=c++ data=0x003771b8 */
/* Reconstruction by an AI agent: port of effect_manager_load_00067e54.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review; MATCH-PENDING matching idiom: StoredData gives the stored copy of EmitterData a type of its own so that it is a call; unused Tag parameter of CountTree::copy (an allocator temporary in its place matches too). */
/* Load the effects: one list file names the textures, a second one the models with their motions. A model holds its
   emitters as joints whose names begin with "effect_"; the rest of such a name is a row of letters with numbers that
   sets up the emitter, as "effect_t3b10i2pu50x100". "loop" and "size<percent>" set up the whole effect. With `append`
   set the effects that are loaded already stay. */
#pragma exceptions off
#pragma inline_depth(8)

void *operator new(unsigned);
inline void *operator new(unsigned, void *p) { return p; }

/* Overload tags of the container library, passed by value. */
struct Tag {};
struct ForwardTag {
    ForwardTag() {}
};

struct CsvFile;
struct EmitEntry;
struct EntryStore;
struct CountTree;
struct DataMap;
struct TextureMap;
struct SlotTable;
struct ModelFile;
struct MotionFile;
struct Texture;
struct EmitterData;
struct Skeleton;

extern "C" {
void FUN_00065884(CsvFile *);                                   /* constructor */
void FUN_000658cc(CsvFile *, int);                              /* destructor */
bool FUN_00065ab8(CsvFile *, const char *, int, const char *);  /* load */
int FUN_00065fa4(CsvFile *);                                    /* number of rows */
int FUN_00066038(CsvFile *, int row, int column);               /* number in a cell */
const char *FUN_000661a8(CsvFile *, int row, int column);       /* text of a cell */
int FUN_000143b0(char *, const char *, ...);                    /* sprintf */
char *FUN_000149a8(char *, const char *);                       /* strcpy */
unsigned FUN_00014a40(const char *);                            /* strlen */
char *FUN_00014cfc(const char *, int);                          /* strrchr */
const char *FUN_00014d64(const char *, const char *);           /* strstr */
int FUN_0001342c();                                             /* rand */
unsigned FUN_0002fe30(Skeleton *);                              /* number of joints */
const char *FUN_0002fe40(Skeleton *, int);                      /* name of a joint */
void *FUN_00051908(void *, const char *name, int);              /* Texture constructor */
void FUN_00051d38(Texture *, float);
void FUN_00051d9c(Texture *, int);
void *FUN_00054130(void *, const char *name, int, int, int, int, int);  /* ModelFile constructor */
void FUN_000541d8(ModelFile *, int);                            /* ModelFile destructor */
void *FUN_000569a4(void *, const char *name, bool share);       /* MotionFile constructor */
void FUN_0006a104();                                            /* destroy the effect manager */
void FUN_0006b59c(int);
void FUN_0006c10c(SlotTable *, unsigned);
void FUN_0006c508(EntryStore *, const EmitEntry *, const EmitEntry *, ForwardTag);
void FUN_0006cce0(CountTree *, const CountTree *);
void FUN_0006cfb0(CountTree *, const char *less, const CountTree *);
void FUN_0006cfd0(DataMap *);                                   /* clear */
void FUN_0006d110(TextureMap *);                                /* clear */
void FUN_0006d250(EntryStore *, const EmitEntry *, Tag);      /* append with growth */
void FUN_0006d294(EntryStore *, unsigned, Tag);               /* drop elements at the end */
}

struct CsvFile {
    const void *vtable;
    int rows[3];

    CsvFile() { FUN_00065884(this); }
    ~CsvFile() { FUN_000658cc(this, -1); }
    bool Load(const char *name, int skip, const char *separators) { return FUN_00065ab8(this, name, skip, separators); }
    int GetRowCount() { return FUN_00065fa4(this); }
    int GetInt(int row, int column) { return FUN_00066038(this, row, column); }
    const char *GetString(int row, int column) { return FUN_000661a8(this, row, column); }
};

struct Texture {
    virtual ~Texture();
    int unk04[17];
};

struct ModelFile {
    int unk00[2];
    Skeleton *skeleton;         /* 0x08 */
    int unk0c[9];

    int GetJointCount() const { return skeleton ? FUN_0002fe30(skeleton) : 0; }
    const char *GetJointName(int i) const { return skeleton ? FUN_0002fe40(skeleton, i) : 0; }
};

struct MotionFile {
    int unk00[4];
};

struct EasedValue {
    short ease;
    short value;
};

/* What an emitter takes from the name of its joint. */
struct EmitEntry {
    short joint;                /* 0x00 */
    short type;                 /* 0x02 t */
    short blend;                /* 0x04 b */
    short interval;             /* 0x06 i */
    short life;                 /* 0x08 l */
    EasedValue angle;           /* 0x0a r */
    EasedValue color;           /* 0x0e t */
    short width[3];             /* 0x12 u: ease, from, to in percent */
    short height[3];            /* 0x18 v */
    EasedValue type2;           /* 0x1e c */
    short unk22;                /* 0x22 e */
    short gravity;              /* 0x24 g */
    short unk26;                /* 0x26 d */

    EmitEntry(int number)
    {
        type = 0;
        blend = 0;
        interval = 0;
        life = 0;
        unk22 = 0;
        gravity = 0;
        unk26 = 0;
        angle.ease = 0;
        angle.value = 0;
        width[0] = 0;
        height[0] = 0;
        type2.ease = 0;
        type2.value = 0;
        color.ease = 0;
        color.value = 0;
        joint = number;
        width[1] = 100;
        width[2] = 100;
        height[1] = 100;
        height[2] = 100;
    }
};

struct EntryStore {
    EmitEntry *data_;
    unsigned size_;
    unsigned capacity_;

    EntryStore();               /* 0x0006a0ac */
    EntryStore(const EntryStore &o) : data_(0), size_(0), capacity_(0)
    {
        FUN_0006c508(this, o.data_, o.data_ + o.size_, ForwardTag());
    }
    ~EntryStore();              /* 0x0006d2a4 */
};

struct EmitEntryVec : EntryStore {
    void clear() { FUN_0006d294(this, size_, Tag()); }
    void push_back(const EmitEntry &x)
    {
        if (size_ < capacity_) {
            new (data_ + size_) EmitEntry(x);
            ++size_;
        } else {
            FUN_0006d250(this, &x, Tag());
        }
    }
};

struct CountTree {
    int size;
    void *root;
    char less;
    void *first;

    CountTree();                /* 0x0006a094 */
    CountTree(const CountTree &o)
    {
        copy(o, Tag());
    }
    void copy(const CountTree &o, Tag)
    {
        FUN_0006cfb0(this, &o.less, &o);
        FUN_0006cce0(this, &o);
    }
    ~CountTree();               /* 0x0006cf54 */
};

struct CountMap : CountTree {
};

struct EmitterData {
    ModelFile *model;           /* 0x00 */
    MotionFile *motion;         /* 0x04 */
    EmitEntryVec entries;       /* 0x08 */
    CountMap counts;            /* 0x14 */
    float scale;                /* 0x24 */
    bool loop;                  /* 0x28 */
};

struct DataPair {
    int first;
    EmitterData second;
};
DataPair MakePair(int, EmitterData);        /* 0x0006a084 */

/* The value of the map: retail calls the copy constructor of EmitterData out of line here (0x00069fd4, see
   emitter_copy_00069fd4.cpp) and inline for the argument of MakePair, so this copy has a type of its own. With
   `#pragma inline_bottom_up on` and `#pragma inline_depth(4)` one class for both gives every word of this function and
   the call; that form is not used because the object then also holds the layers' destructors, which were not found
   in the game and which the check cannot place. */
struct StoredData : EmitterData {
    StoredData(const EmitterData &o);
};
struct DataEntry {
    const int key;
    StoredData value;
    DataEntry(const DataPair &o) : key(o.first), value(o.second) {}
};
struct TextureEntry {
    int key;
    Texture *value;
    TextureEntry(int k, Texture *v) : key(k), value(v) {}
};

struct TextureNode;
struct TextureIt {
    TextureNode *node;
    TextureIt(TextureNode *n) : node(n) {}
};
struct InsertResult {
    void *node;
    bool inserted;
};

extern "C" {
TextureIt FUN_0006c7e8(TextureMap *, const int &);              /* find */
InsertResult FUN_0006d150(TextureMap *, const TextureEntry &);  /* insert */
InsertResult FUN_0006d010(DataMap *, const DataEntry &);        /* insert */
}

struct DataMap {
    int size;
    void *header[3];
    DataMap();                  /* 0x0006a0ec */
    ~DataMap();
    void clear() { FUN_0006cfd0(this); }
};

struct SlotTable {
    unsigned count;
    void *items;
    unsigned char *used;
    SlotTable();                /* 0x0006a0d8 */
    ~SlotTable();
};

struct TextureMap {
    int size;
    TextureNode *header[3];
    TextureMap();               /* 0x0006a0c0 */
    ~TextureMap();
    TextureIt end() { return TextureIt((TextureNode *)header); }
    void clear() { FUN_0006d110(this); }
};

struct EffectManager {
    DataMap effects;            /* 0x00 */
    SlotTable slots;            /* 0x10 */
    TextureMap textures;        /* 0x1c */
};

extern "C" {
extern int DAT_003daf60;                                        /* seed */
extern EffectManager *DAT_003daf68;
}

static inline void GetFolder(char *folder, const char *name)
{
    if (name) {
        FUN_000149a8(folder, name);
        char *slash = FUN_00014cfc(folder, '/');
        if (slash)
            slash[1] = 0;
    }
}

extern "C" void FUN_000692a8(const char *textureList, const char *modelList, unsigned slots, bool share, bool append)
{
    if (!append) {
        FUN_0006a104();
        DAT_003daf68 = new EffectManager;
    }
    if (!append)
        DAT_003daf68->textures.clear();
    CsvFile file;
    char folder[256];
    char name[256];
    if (!file.Load(textureList, 1, ","))
        return;
    GetFolder(folder, textureList);
    for (int i = 0; i < file.GetRowCount(); i++) {
        FUN_000143b0(name, "%s%s", folder, file.GetString(i, 1));
        void *memory = operator new(sizeof(Texture));
        if (memory)
            memory = FUN_00051908(memory, name, 0);
        Texture *texture = (Texture *)memory;
        FUN_00051d9c(texture, 1);
        FUN_00051d38(texture, 3000.0f);
        int id = file.GetInt(i, 0);
        if (FUN_0006c7e8(&DAT_003daf68->textures, id).node != DAT_003daf68->textures.end().node) {
            if (texture) {
                delete texture;
                texture = 0;
            }
        }
        FUN_0006d150(&DAT_003daf68->textures, TextureEntry(id, texture));
    }

    if (!append)
        DAT_003daf68->effects.clear();
    if (!file.Load(modelList, 1, ","))
        return;
    GetFolder(folder, modelList);
    for (int i = 0; i < file.GetRowCount(); i++) {
        unsigned id = file.GetInt(i, 0);
        FUN_000143b0(name, "%s%s.i3r", folder, file.GetString(i, 1));
        EmitterData data;
        void *memory = operator new(sizeof(ModelFile));
        if (memory)
            memory = FUN_00054130(memory, name, 0, 0, 0, 0, 0);
        data.model = (ModelFile *)memory;
        if (!data.model->skeleton) {
            if (data.model) {
                FUN_000541d8(data.model, 1);
                data.model = 0;
            }
            break;
        }
        FUN_000143b0(name, "%s%s.i3m", folder, file.GetString(i, 1));
        memory = operator new(sizeof(MotionFile));
        if (memory)
            memory = FUN_000569a4(memory, name, share);
        data.motion = (MotionFile *)memory;
        data.entries.clear();
        data.scale = 1.0f;
        data.loop = false;
        for (int j = 0; j < data.model->GetJointCount(); j++) {
            const char *s = data.model->GetJointName(j);
            const char *end = s + FUN_00014a40(s);
            s = FUN_00014d64(s, "effect_");
            if (!s)
                continue;
            s += FUN_00014a40("effect_");
            if (FUN_00014d64(s, "loop")) {
                data.loop = true;
            } else if (FUN_00014d64(s, "size")) {
                s += FUN_00014a40("size");
                int percent = 0;
                for (unsigned k = 0; k < FUN_00014a40(s); k++) {
                    char c = s[k];
                    if (c < '0' || c > '9')
                        break;
                    percent *= 10;
                    percent += c - '0';
                }
                data.scale = percent * 0.01f;
            } else {
                EmitEntry entry(j);
                bool particle = false;
                bool uniform = false;
                bool minus = false;
                short *value = 0;
                for (; s < end; s++) {
                    int c = *s;
                    if (!value) {
                        if (particle) {
                            switch (c) {
                            case 'l':
                            case 'L':
                                value = &entry.life;
                                break;
                            case 'r':
                            case 'R':
                                value = &entry.angle.ease;
                                break;
                            case 'u':
                            case 'U':
                                entry.width[1] = 0;
                                entry.width[2] = 0;
                                value = entry.width;
                                break;
                            case 'v':
                            case 'V':
                                entry.height[1] = 0;
                                entry.height[2] = 0;
                                value = entry.height;
                                break;
                            case 's':
                            case 'S':
                                entry.width[1] = 0;
                                entry.width[2] = 0;
                                value = entry.width;
                                uniform = true;
                                break;
                            case 't':
                            case 'T':
                                value = &entry.color.ease;
                                break;
                            case 'c':
                            case 'C':
                                value = &entry.type2.ease;
                                break;
                            case 'e':
                            case 'E':
                                value = &entry.unk22;
                                break;
                            case 'g':
                            case 'G':
                                value = &entry.gravity;
                                break;
                            case 'd':
                            case 'D':
                                value = &entry.unk26;
                                break;
                            }
                        } else {
                            switch (c) {
                            case 't':
                            case 'T':
                                value = &entry.type;
                                break;
                            case 'b':
                            case 'B':
                                value = &entry.blend;
                                break;
                            case 'p':
                            case 'P':
                                particle = true;
                                break;
                            case 'i':
                            case 'I':
                                value = &entry.interval;
                                break;
                            }
                        }
                    } else {
                        short *done = 0;
                        if (c == '_') {
                            done = value;
                            value = 0;
                            particle = false;
                        } else if (c >= '0' && c <= '9') {
                            *value *= 10;
                            *value += (short)(c - '0');
                        } else if (c == 'x') {
                            done = value;
                            value++;
                        } else if (c == 'm') {
                            minus = true;
                        } else {
                            done = value;
                            value = 0;
                            s--;
                        }
                        if (done && minus) {
                            minus = false;
                            *done = -*done;
                        }
                    }
                }
                if (uniform) {
                    unsigned k = 0;
                    do {
                        entry.height[k] = entry.width[k];
                    } while (++k < 3);
                }
                if (entry.angle.ease >= 4)
                    entry.angle.ease = 0;
                if (entry.color.ease >= 4)
                    entry.color.ease = 0;
                if (entry.width[0] >= 4)
                    entry.width[0] = 0;
                if (entry.height[0] >= 4)
                    entry.height[0] = 0;
                if (entry.type2.ease >= 4)
                    entry.type2.ease = 0;
                if (entry.type2.value >= 6)
                    entry.type2.value = 0;
                if (entry.blend >= 6)
                    entry.blend = 0;
                if (entry.life <= 0)
                    entry.life = 1;
                if (entry.interval <= 0)
                    entry.interval = 1;
                data.entries.push_back(entry);
            }
        }
        FUN_0006d010(&DAT_003daf68->effects, MakePair(id, data));
        FUN_0006b59c(DAT_003daf68->effects.size - 1);
    }
    if (!append)
        FUN_0006c10c(&DAT_003daf68->slots, slots);
    DAT_003daf60 = FUN_0001342c();
}
