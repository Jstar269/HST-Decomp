/* HSTMATCH module=hstp_trans_main.prx start=0x0001f054 end=0x0001f0f0 symbol=FUN_0001f054 lang=c++ */
/* Reconstruction by an AI agent: port of release_holder_nodes_0001f294.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Tag
{
};

struct Releasable
{
    virtual void release(int mode);
};

struct Node
{
    char pad00[8];
    Releasable *obj;
};

struct Holder
{
    int pad00;
    int keyCode;
    int count;
    Node *node;
};

extern "C" {
extern const char DAT_0037521c[];
extern const char DAT_0037525c[];
extern const char DAT_00375268[];
void FUN_0001ecfc(const char *, ...);
}

extern "C" void FUN_0001f054(Holder *self, Tag tag)
{
    if (self->count)
    {
        Node **pp = &self->node;
        while (self->count)
        {
            Node *n = *pp;
            if (n->obj)
                n->obj->release(1);
        }
    }
    if (!(self->keyCode == 0x01234567))
    {
        FUN_0001ecfc(DAT_0037521c, DAT_00375268, DAT_0037525c, 248);
        for (;;)
        {
        }
    }
}
