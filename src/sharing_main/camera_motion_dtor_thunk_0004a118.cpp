/* HSTMATCH module=hstp_trans_main.prx start=0x0004a118 end=0x0004a128 symbol=@48@432@__dt__12CameraMotionFv lang=c++ vtables=0x003b0264 helpers=__dt__12CameraMotionFv@0x00049200-0x00049280 */
/* Reconstruction by an AI agent from the disassembly (Claude Code, claude-opus-5-6); exact match verified; names and types await human review. */
/* The compiler's thunk of the camera motion's destructor for a call through its virtual base AnimatedModel. */
#pragma RTTI off
/* The model whose animation moves the camera. */
class AnimatedModel {
public:
    virtual ~AnimatedModel();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual int Virtual4();
    virtual int Virtual5();
    virtual int Virtual6();
    char pad004[0x1b0 - 4];
} __attribute__((aligned(16)));

class CameraMotion : public virtual AnimatedModel {
public:
    virtual ~CameraMotion();
    char pad08[0x28];
};

CameraMotion::~CameraMotion() {}
