/* HSTMATCH module=hstp_trans_main.prx start=0x00055d60 end=0x00055fd0 symbol=FUN_00055d60 lang=c++ */
/* Reconstruction by an AI agent: port of bone_world_matrix_00055240.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Mat {
    float m[16];
    Mat() {}
    Mat(const Mat &o) {
        m[0] = o.m[0];
        m[1] = o.m[1];
        m[2] = o.m[2];
        m[3] = o.m[3];
        m[4] = o.m[4];
        m[5] = o.m[5];
        m[6] = o.m[6];
        m[7] = o.m[7];
        m[8] = o.m[8];
        m[9] = o.m[9];
        m[10] = o.m[10];
        m[11] = o.m[11];
        m[12] = o.m[12];
        m[13] = o.m[13];
        m[14] = o.m[14];
        m[15] = o.m[15];
    }
};
struct Model {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Mat *Bones();
    char pad[0x88];
    int count;
};
extern Mat DAT_002cc260;
extern "C" {
extern const char DAT_00376ae0[], DAT_00376b0c[], DAT_00376b18[];
void FUN_00055fdc(const char *, ...);
Mat FUN_00056160(Model *);
Mat FUN_00022598(const Mat &, const Mat &);
}

extern "C" Mat FUN_00055d60(Model *model, int idx)
{
    if (!model->count) {
        FUN_00055fdc(DAT_00376ae0, DAT_00376b0c, DAT_00376b18, 199);
        for (;;) {}
    }
    if (model->count && idx >= 0) {
        Mat b = model->Bones()[idx];
        Mat w = FUN_00056160(model);
        Mat r = FUN_00022598(w, b);
        return r;
    }
    return DAT_002cc260;
}
