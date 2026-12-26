/* HSTMATCH module=EBOOT.BIN start=0x00068cb0 end=0x00068e54 symbol=FUN_00068cb0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
struct Object { virtual ~Object(); };
struct Link { Link *left, *right; unsigned parent; int key; };
struct Asset { void *texture, *model; };
struct NodeA : Link { Asset asset; };
struct NodeB : Link { Object *item; };
template<class T> struct Tree {
    unsigned size;
    T *root;
    int compare;
    T *first;
    T *end() { return reinterpret_cast<T *>(&root); }
};
struct Buffer { void *data; unsigned size, capacity; ~Buffer(); };
extern "C" void FUN_0006abcc(Buffer *);
extern "C" void FUN_00055e48(void *, int);
extern "C" void FUN_00053718(void *, int);
extern "C" void FUN_000643e8(void *);
extern "C" void FUN_0006bc0c(Tree<NodeB> *, int);
extern "C" void FUN_0006bacc(Tree<NodeA> *, int);
inline Buffer::~Buffer() { FUN_0006abcc(this); }

struct Assets : Tree<NodeA> {
    ~Assets() { FUN_0006bacc(this, 0); }
};
struct Objects : Tree<NodeB> {
    ~Objects() { FUN_0006bc0c(this, 0); }
};
template<class T> struct TreeOwner : T { ~TreeOwner() {} };
template<class T> struct TreeMap : TreeOwner<T> { ~TreeMap() {} };
template<class T> struct ResourceMap : TreeMap<T> { ~ResourceMap() {} };
struct Manager {
    ResourceMap<Assets> assets;
    Buffer buffer;
    ResourceMap<Objects> objects;
};
extern "C" Manager *DAT_00331c28;

extern "C" void FUN_00068cb0()
{
    if (DAT_00331c28) {
        FUN_0006abcc(&DAT_00331c28->buffer);
        for (NodeA *it = DAT_00331c28->assets.first; it != DAT_00331c28->assets.end(); FUN_000643e8(&it)) {
            Asset *n = &it->asset;
            if (n->model) {
                FUN_00055e48(n->model, 1);
                n->model = 0;
            }
            if (n->texture) {
                FUN_00053718(n->texture, 1);
                n->texture = 0;
            }
        }
        for (NodeB *it = DAT_00331c28->objects.first; it != DAT_00331c28->objects.end(); FUN_000643e8(&it)) {
            if (it->item) {
                delete it->item;
                it->item = 0;
            }
        }
    }
    if (DAT_00331c28) {
        delete DAT_00331c28;
        DAT_00331c28 = 0;
    }
}
