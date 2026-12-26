/* HSTMATCH module=EBOOT.BIN start=0x000e59e4 end=0x000e5b9c symbol=FUN_000e59e4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm7); exact match verified; names and types await human review. */
/* Rebuilds the holder's two nodes: frees the old ones, creates new ones in a neutral grey and attaches them. */
#define NODE_SIZE 0xc0

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
struct Node {
    virtual ~Node();
    char pad04[0xac];
    Vec4 colour;        /* 0xb0 */
    void SetColour(Vec4 c) { colour = c; }
};
struct Holder {
    char pad00[0x40];
    Node *first;        /* 0x40 */
    Node *second;       /* 0x44 */
    char pad48[0x80 - 0x48];
    int unk80;
};
extern "C" {
void *FUN_00000bcc(int size); /* operator new */
Node *FUN_000e3944(Node *node, Holder *owner, int model, int arg); /* Node constructor */
void FUN_0001f21c(Holder *owner, Node *node);
}
inline void Destroy(Node *&node)
{
    if (node) {
        delete node;
        node = 0;
    }
}

extern "C" void FUN_000e59e4(Holder *self, int first_model, int second_model, int arg)
{
    Node *node;

    if (self->first)
        Destroy(self->first);
    if (self->second)
        Destroy(self->second);

    node = (Node *)FUN_00000bcc(NODE_SIZE);
    if (node != 0)
        node = FUN_000e3944(node, self, first_model, arg);
    self->first = node;
    node->SetColour(Vec4(128.0f, 128.0f, 128.0f, 128.0f));

    node = (Node *)FUN_00000bcc(NODE_SIZE);
    if (node != 0)
        node = FUN_000e3944(node, self, second_model, arg);
    self->second = node;
    node->SetColour(Vec4(128.0f, 128.0f, 128.0f, 128.0f));

    FUN_0001f21c(self, self->first);
    FUN_0001f21c(self, self->second);
    self->unk80 = 0;
}
