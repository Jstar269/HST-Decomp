/* The base classes of a scene: the object the scene manager updates and draws, and the screen with the panes of a layout. The tables of
 * virtual functions give the order of the functions; v2 and v4 have no known purpose. */
#ifndef HST_SCENE_OBJECT_H
#define HST_SCENE_OBJECT_H

struct SceneObject {
    SceneObject();
    virtual ~SceneObject();
    virtual void Update();
    virtual void v2();
    virtual void Draw();
    virtual void v4();
    char pad04[0x38];
};

struct LayoutScreen {
    LayoutScreen();
    virtual ~LayoutScreen();
    virtual void ForEachPane();
    virtual void ForEachPaneLate();
    virtual void DrawNodes();
    virtual void CreateRoot();
    virtual void CreatePane();
    char pad04[0x50];
};

#endif
