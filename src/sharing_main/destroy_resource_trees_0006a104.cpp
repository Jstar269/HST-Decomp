/* HSTMATCH module=hstp_trans_main.prx start=0x0006a104 end=0x0006a2a8 symbol=FUN_0006a104 lang=c++ */
/* Clone of src/eboot/destroy_resource_trees_00068cb0.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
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
extern "C" void FUN_0006c1b4(Buffer *);
extern "C" void FUN_000569f4(void *, int);
extern "C" void FUN_000541d8(void *, int);
extern "C" void FUN_000652ac(void *);
extern "C" void FUN_0006d1f4(Tree<NodeB> *, int);
extern "C" void FUN_0006d0b4(Tree<NodeA> *, int);
inline Buffer::~Buffer() { FUN_0006c1b4(this); }

struct Assets : Tree<NodeA> {
    ~Assets() { FUN_0006d0b4(this, 0); }
};
struct Objects : Tree<NodeB> {
    ~Objects() { FUN_0006d1f4(this, 0); }
};
template<class T> struct TreeOwner : T { ~TreeOwner() {} };
template<class T> struct TreeMap : TreeOwner<T> { ~TreeMap() {} };
template<class T> struct ResourceMap : TreeMap<T> { ~ResourceMap() {} };
struct Manager {
    ResourceMap<Assets> assets;
    Buffer buffer;
    ResourceMap<Objects> objects;
};
extern "C" Manager *DAT_003daf68;

extern "C" void FUN_0006a104()
{
    if (DAT_003daf68) {
        FUN_0006c1b4(&DAT_003daf68->buffer);
        for (NodeA *it = DAT_003daf68->assets.first; it != DAT_003daf68->assets.end(); FUN_000652ac(&it)) {
            Asset *n = &it->asset;
            if (n->model) {
                FUN_000569f4(n->model, 1);
                n->model = 0;
            }
            if (n->texture) {
                FUN_000541d8(n->texture, 1);
                n->texture = 0;
            }
        }
        for (NodeB *it = DAT_003daf68->objects.first; it != DAT_003daf68->objects.end(); FUN_000652ac(&it)) {
            if (it->item) {
                delete it->item;
                it->item = 0;
            }
        }
    }
    if (DAT_003daf68) {
        delete DAT_003daf68;
        DAT_003daf68 = 0;
    }
}
