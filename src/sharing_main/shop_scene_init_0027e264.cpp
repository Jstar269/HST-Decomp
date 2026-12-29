/* HSTMATCH module=hstp_trans_main.prx start=0x0027e264 end=0x0027e63c symbol=FUN_0027e264 lang=c++ */
/* Clone of src/eboot/shop_scene_init_0026d224.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Shop scene init: reads chrsel_param_scroll.csv by row position, loads face_dummy.i3r; see docs/DATA-TABLES.md */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/shop_scene.h"
#include "hst/table_reader.h"

struct Vec4 { float x, y, z, w; };

/* Model object with a virtual Load (path, then five arguments). */
struct ShopModel {
    virtual void m0();
    virtual void m1();
    virtual void Load(const char *, int, int, int, int, int);
};

extern "C" char DAT_003b3e6c;
extern "C" char DAT_003b7ebc;
extern "C" char DAT_003a6e1c[];
extern "C" char DAT_003a6e2c[];
extern "C" char DAT_003a6e4c[];
extern "C" char DAT_003a6e74[];
extern "C" char DAT_003a6ea0[];
extern "C" char DAT_003a6ec0[];
extern "C" char DAT_003a6eec[];
extern "C" char DAT_003eaad8;
extern "C" int DAT_003da704;
extern "C" int DAT_003e1a08;

extern "C" {
void *FUN_00010184(int, int);
void FUN_0001bb2c(void *, void *, int);
void FUN_0001c684(void *, int, void *);
void FUN_00109a44(void *, void *, int);
void *FUN_00000bcc(int);
void *FUN_0010873c(void *);
void *FUN_000577ec(void *);
void FUN_001c0fa8(void *);
void FUN_001090f4(void *, int);
void FUN_00108e6c(void *, float);
void *FUN_00231c28(void *, int);
void FUN_00232650(void *, float, float);
void *FUN_0022cd38(void *);
void FUN_00065884(TableReader *);
void FUN_00065ab8(TableReader *, void *, int, void *);
int FUN_00066038(TableReader *, int, int);
void FUN_0001c73c(void *);
int FUN_0001c848();
int FUN_0001c8a0();
void FUN_000104e0(void *);
void FUN_002a5278(void *);
void FUN_001c1f44(void *, int);
void FUN_0005c700(void *, int);
float FUN_0000c018(float);
void FUN_0005c85c(void *, float, float, float, float, float, float);
void FUN_0005d3f4(void *, float, float, float, float);
void FUN_0005d580(void *, int, Vec4 *, Vec4 *);
void FUN_0005c8e0(void *);
void *FUN_0008f170(int);
void FUN_000658cc(TableReader *, int);

/* Builds the shop scene: layout widgets, the model, the camera and the scroll parameters read from the table. */
int FUN_0027e264(ShopScene *scene)
{
    void *buf = FUN_00010184(0x40, 0x280000);
    FUN_0001bb2c(&DAT_003b3e6c, buf, 0x280000);
    FUN_0001c684(&DAT_003b7ebc, 1, DAT_003a6e1c);
    FUN_00109a44(scene->pane, DAT_003a6e2c, 0);
    void *p = FUN_00000bcc(SHOP_PANE_SIZE);
    if (p != 0) {
        p = FUN_0010873c(p);
    }
    scene->widget_fc = (ShopWidget *)p;
    FUN_00109a44(p, DAT_003a6e4c, 0);
    void *q = FUN_00000bcc(0x1b0);
    ShopModel *model;
    if (q != 0) {
        model = (ShopModel *)FUN_000577ec(q);
        scene->model = model;
    } else {
        scene->model = (ShopModel *)q;
        model = (ShopModel *)q;
    }
    model->Load(DAT_003a6e74, 0, 0, 0, 0, 0);
    FUN_001c0fa8(&DAT_003eaad8);
    p = FUN_00000bcc(SHOP_PANE_SIZE);
    if (p != 0) {
        p = FUN_0010873c(p);
    }
    scene->widget_100 = (ShopWidget *)p;
    FUN_00109a44(p, DAT_003a6ea0, 0);
    FUN_001090f4(scene->widget_100, -2);
    FUN_00108e6c(scene->widget_100, 2000.0f);
    void *r = FUN_00000bcc(0xcc);
    void *rm;
    if (r != 0) {
        rm = FUN_00231c28(r, 1);
        scene->widget_a0c = (ShopWidget *)rm;
    } else {
        scene->widget_a0c = (ShopWidget *)r;
        rm = r;
    }
    FUN_001090f4(rm, -1);
    FUN_00232650(scene->widget_a0c, 110.0f, 50.0f);
    void *s = FUN_00000bcc(0x210);
    void *sm;
    if (s != 0) {
        sm = FUN_0022cd38(s);
        scene->widget_a3c = (ShopWidget *)sm;
    } else {
        scene->widget_a3c = (ShopWidget *)s;
        sm = s;
    }
    FUN_001090f4(sm, -1);
    TableReader table;
    FUN_00065884(&table);
    FUN_00065ab8(&table, DAT_003a6ec0, 0, DAT_003a6eec);
    scene->scroll_params[0] = FUN_00066038(&table, 0, 1);
    scene->scroll_params[1] = FUN_00066038(&table, 1, 1);
    scene->scroll_params[2] = FUN_00066038(&table, 2, 1);
    FUN_0001c73c(&DAT_003b7ebc);
    int base = FUN_0001c848();
    int size = FUN_0001c8a0();
    FUN_0001bb2c(&DAT_003b3e6c, (void *)base, size);
    if (buf != 0) {
        FUN_000104e0(buf);
    }
    FUN_002a5278(scene->sub920);
    FUN_001c1f44(&DAT_003eaad8, 8);
    FUN_00108e6c(scene->pane, 2000.0f);
    FUN_001090f4(scene->pane, 4);
    FUN_0005c700(&scene->camera, DAT_003da704);
    scene->camera.vec1d0[0] = 0.0f;
    scene->camera.vec1d0[1] = -1.0f;
    scene->camera.vec1d0[2] = 5.0f;
    scene->camera.vec1d0[3] = 1.0f;
    scene->camera.vec1e0[0] = 0.0f;
    scene->camera.vec1e0[1] = 0.2f;
    scene->camera.vec1e0[2] = -1.0f;
    scene->camera.vec1e0[3] = 1.0f;
    scene->camera.fov = 45.0f;
    scene->camera.tan_half_fov = FUN_0000c018(scene->camera.fov * 0.008726646f);
    scene->camera.near_z = 0.1f;
    scene->camera.far_z = 1000.0f;
    FUN_0005c85c(&scene->camera, 0.0f, 0.0f, 480.0f, 272.0f, 240.0f, 136.0f);
    FUN_0005d3f4(&scene->camera, 1.0f, 1.0f, 1.0f, 1.0f);
    Vec4 vec_a;
    Vec4 vec_b;
    vec_a.z = -1.0f;
    vec_a.w = 1.0f;
    vec_b.x = 1.0f;
    vec_b.y = 1.0f;
    vec_b.z = 1.0f;
    vec_b.w = 1.0f;
    vec_a.x = 0.0f;
    vec_a.y = 0.0f;
    FUN_0005d580(&scene->camera, 0, &vec_a, &vec_b);
    FUN_0005c8e0(&scene->camera);
    void *widget = FUN_0008f170(DAT_003e1a08);
    if (widget != 0) {
        FUN_00108e6c(widget, 2100.0f);
    }
    FUN_000658cc(&table, -1);
    return 1;
}
}
