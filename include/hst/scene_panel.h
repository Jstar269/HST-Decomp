#ifndef HST_SCENE_PANEL_H
#define HST_SCENE_PANEL_H

/* Scene object with an item list and a current panel (once-per-update scene step, 0x001c6354). */

struct ScenePanelItem {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual int v34();
    char pad04[0x54 - 4];
    unsigned char active;
};

struct ScenePanelIter {
    ScenePanelItem **mIt;
    ScenePanelIter(ScenePanelItem **p) : mIt(p) {}
};
inline bool operator==(const ScenePanelIter &a, const ScenePanelIter &b) { return a.mIt == b.mIt; }
inline bool operator!=(const ScenePanelIter &a, const ScenePanelIter &b) { return !(a == b); }

struct ScenePanelItems {
    ScenePanelItem **data;
    int size;
    ScenePanelIter begin() const { return ScenePanelIter(data); }
    ScenePanelIter end() { return ScenePanelIter(data + size); }
};

struct ScenePanelOwner {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
};

struct ScenePanel {
    char pad0[4];
    int state;
    int tick;
    char padC[0x20 - 0xc];
    ScenePanelOwner *owner;
    char pad24[0x61 - 0x24];
    unsigned char shown;
    unsigned char pending;
    unsigned char ready;
    char pad64[0xfc - 0x64];
    int limit;
};

struct ScenePanelScene {
    char pad0[0x40];
    ScenePanelItems items;
    char pad48[0x15c - 0x48];
    ScenePanel *panel;
    char pad160[0x18c - 0x160];
    unsigned char notify;
};

union ScenePanelColor {
    unsigned char c[4];
    unsigned int rgba;
};

#endif
