/* HSTMATCH module=hstp_trans_main.prx start=0x000bac2c end=0x000bb05c symbol=FUN_000bac2c lang=c++ data=0x0037b058 */
/* Reconstruction by an AI agent: port of debug_player_nodes_000b793c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Builds the "Player" branch of the debug tree: one group per player with its model parts below it. */
struct A_003073ac {
    virtual void key_003073ac();
    virtual ~A_003073ac() {}
    A_003073ac *parent;
    A_003073ac() : parent(0) {}
};
struct B_00307388 : A_003073ac {
    virtual void key_00307388();
    virtual ~B_00307388() {}
};
struct D_00307364 : B_00307388 {
    virtual void key_00307364();
    virtual ~D_00307364() {}
};
struct D_00307340 : B_00307388 {
    virtual void key_00307340();
    virtual ~D_00307340() {}
};
extern "C" {


int FUN_000143b0(char *, const char *, ...);
char *FUN_000149a8(char *, const char *);
}
#pragma exceptions off
void *operator new(unsigned size);


struct C_000b7d6c : B_00307388 {
    int player;
    char name[16];
    C_000b7d6c(int player_, const char *title = "Player  ") : player(player_)
    {
        FUN_000149a8(name, title);
        name[7] = '0' + player_;
    }
    virtual void key_000b7d6c();
    virtual ~C_000b7d6c();
};
struct D_000b9fa0 : C_000b7d6c {
    char node[16];
    D_000b9fa0(int player_, const char *title, const char *node_) : C_000b7d6c(player_)
    {
        FUN_000149a8(name, title);
        FUN_000149a8(node, node_);
    }
    virtual void key_000b9fa0();
    virtual ~D_000b9fa0();
};
struct D_000b9efc : C_000b7d6c {
    char node[16];
    D_000b9efc(int player_, const char *title, const char *node_) : C_000b7d6c(player_)
    {
        FUN_000149a8(name, title);
        FUN_000149a8(node, node_);
    }
    virtual void key_000b9efc();
    virtual ~D_000b9efc();
};
struct C_0016a838 : A_003073ac {
    C_0016a838(const char *title);
    char pad[0x18];

};
struct NodeIter {
    A_003073ac **p;
    NodeIter(const NodeIter &);
};
struct Menu { char pad[0xa8]; C_0016a838 *root; };
struct Rules { char pad[0x45]; unsigned char singles; };
extern "C" {
extern Rules *DAT_003e1e84;
NodeIter FUN_0016a9fc(C_0016a838 *, void *);
}

extern "C" void FUN_000bac2c(Menu *self)
{
    FUN_0016a9fc(self->root, new D_00307364);
    FUN_0016a9fc(self->root, new D_00307340);
    C_0016a838 *players = new C_0016a838("Player");
    int n = DAT_003e1e84->singles ? 2 : 4;
    for (int i = 0; i < n; i++) {
        char title[16];
        FUN_000143b0(title, "Player %d", i);
        C_0016a838 *group = new C_0016a838(title);
        FUN_0016a9fc(group, new C_000b7d6c(i));
        FUN_0016a9fc(group, new D_000b9fa0(i, "Neck", "Bip01Neck"));
        FUN_0016a9fc(group, new D_000b9fa0(i, "Pelvis", "Bip01Pelvis"));
        FUN_0016a9fc(group, new D_000b9fa0(i, "pc_lctr", "pc_locator"));
        FUN_0016a9fc(group, new D_000b9efc(i, "Rckt hit", "node_hit"));
        FUN_0016a9fc(players, group);
    }
    FUN_0016a9fc(self->root, players);
}
