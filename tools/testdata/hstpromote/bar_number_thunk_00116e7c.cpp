/* HSTMATCH module=EBOOT.BIN start=0x00116e7c end=0x00116e8c symbol=@128@208@__dt__9BarNumberFv lang=c++ vtables=0x00307cf0 helpers=__dt__9BarNumberFv@0x00113314-0x001133a8 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Test fixture (tools/test_hstpromote.py): a class with a virtual base. The compiler writes its destructor, its vtable and the thunk
 * through which the destructor is called by way of the base. */
#pragma RTTI off
class PaneRoot {
public:
    virtual ~PaneRoot();
};

class SpritePane : public PaneRoot {
public:
    virtual ~SpritePane() {}
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual void Setup();
    virtual void Update();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    char pad04[0xd0 - 4];
} __attribute__((aligned(16)));

/* The digits of a progress bar. */
class BarNumber : public virtual SpritePane {
public:
    char pad04[0x7c - 4];
    virtual ~BarNumber();
};

BarNumber::~BarNumber() {}
