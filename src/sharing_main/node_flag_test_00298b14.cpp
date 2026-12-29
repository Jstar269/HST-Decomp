/* HSTMATCH module=hstp_trans_main.prx start=0x00298b14 end=0x00298b5c symbol=FUN_00298b14 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the list is the cursor class of 0x0014cd50 and 0x0014ee3c, with the same two members; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the node is tested for null twice, in Valid() and in Differs(). */
struct NodeData {
    int unk0;
    int unk4;
    int unk8;
};

struct Node {
    int unk0;
    NodeData data;              /* 0x04 */
};

/* A cursor in a container; the same class as in cursor_value_0014cd50.cpp. */
struct Cursor {
    int unk0;
    Node *node;                 /* 0x04 */
    int unk08[3];
    NodeData *current;          /* 0x14 */

    bool Differs() const { return !(!node || current == &node->data); }
    bool Valid() const { return node != 0 && Differs(); }
};

struct CursorOwner {
    int unk0;
    int unk4;
    Cursor *cursor;             /* 0x08 */
};

/* True when the cursor has a node and does not stand on that node's own data. */
extern "C" bool FUN_00298b14(CursorOwner *self)
{
    return self->cursor->Valid();
}
