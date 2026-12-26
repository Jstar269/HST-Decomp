/* HSTMATCH module=hstp_trans_main.prx start=0x00268090 end=0x00268630 symbol=FUN_00268090 lang=c++ */
/* Reconstruction by an AI agent: port of scene_menu_base_00257be0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/scene_menu_base.h"
#include "hst/screen_obj.h"

extern "C" {
extern u8 DAT_003b264c;
extern u8 DAT_003b2c34;
extern SceneConfig_00257be0 *DAT_003e1a08;
extern ScreenEnv *DAT_003e1e04;
extern char *DAT_003ea8e8;
extern int DAT_003f39a8;
extern u8 DAT_003eaaf6;
extern u8 DAT_003eaad8;

extern const char DAT_003a6248[];
extern const char DAT_003a6250[];
extern const char DAT_003a6254[];
extern const char DAT_003a6260[];
extern const char DAT_003a6268[];
extern const char DAT_003a6270[];
extern const char DAT_003a627c[];
extern const char DAT_003a6284[];
extern const char DAT_003a6290[];
extern const char DAT_003a629c[];
extern const char DAT_003a62a8[];
extern const char DAT_003a62b0[];
extern const char DAT_003a62b8[];
extern const char DAT_003a62c0[];
extern const char DAT_003a62c8[];
extern const char DAT_003a62d4[];
extern const char DAT_003a62e0[];
extern const char DAT_003a62ec[];
extern const char DAT_003a62f8[];
extern const char DAT_003a6304[];
extern const char DAT_003a6310[];
extern const char DAT_003a631c[];
extern const char DAT_003a6328[];
extern const char DAT_003a6334[];
extern const char DAT_003a6340[];
extern const char DAT_003a634c[];
extern const char DAT_003a6358[];
extern const char DAT_003a6364[];
extern const char DAT_003a6370[];
extern const char DAT_003a637c[];
extern const char DAT_003a6388[];
extern const char DAT_003a6394[];
extern const char DAT_003a639c[];
extern const char DAT_003a63a4[];
extern const char DAT_003a63ac[];
extern const char DAT_003a63b8[];

extern void *FUN_0010873c(void *);
extern void FUN_00263fa0(void *);
extern void FUN_000007f4(void *, void (*)(void), void (*)(void), int, int);
extern void FUN_0008e5ec(void);
extern void FUN_0008eec4(void);
extern void FUN_001c10e8(void *);
extern void FUN_00109a44(void *, void *, int);
extern SceneMenuGroup *FUN_00109304(void *, const char *, int);
extern UiNode *FUN_00108124(void *, const char *);
extern void FUN_00108dac(void *);
extern void FUN_00113a50(SceneMenuItem *);
extern void FUN_00265cd4(UiNode **, u8, SceneMenuGroup **, SceneMenuGroup **);
}

extern "C" SceneMenuBase *FUN_00268090(SceneMenuBase *self, void *argument)
{
  int player_count;
  SceneMenuGroup *menu_group;
  UiNode *node;
  SceneMenuItem *item;

  FUN_0010873c(self);
  self->finder.vtable = &DAT_003b264c;
  self->field_54 = 0;
  self->field_55 = 0;
  self->field_58 = 0;
  self->finder.vtable = &DAT_003b2c34;
  FUN_00263fa0(self->component_60);
  self->region.ready = 1;
  self->region.active_game = DAT_003e1a08->game;
  self->region.field_6e8 = 0;
  FUN_000007f4(&self->entries[0][0], FUN_0008e5ec, FUN_0008eec4, 0x458, 4);
  FUN_001c10e8(&DAT_003eaad8);
  self->region.single_player =
      self->region.active_game->mode == 0;
  if (self->region.single_player != 0) {
    player_count = 2;
  } else {
    player_count = 4;
  }
  self->region.player_count_minus_one = player_count - 1;
  FUN_00109a44(self, argument, 0);

  self->region.title_node = FUN_00109304(self, DAT_003a6248, 0);
  self->region.key_assign_node = FUN_00109304(self, DAT_003a6250, 0);
  if (self->region.key_assign_node == 0) {
    self->region.key_assign_node = FUN_00109304(self, DAT_003a6254, 0);
  }
  self->region.command_node = FUN_00109304(self, DAT_003a6260, 0);
  self->region.doubles_node = FUN_00109304(self, DAT_003a6268, 0);
  self->region.handicap_node = FUN_00109304(self, DAT_003a6270, 0);
  self->region.banner_node = FUN_00109304(self, DAT_003a627c, 0);
  self->region.single_player_nodes[0] = FUN_00109304(self, DAT_003a6284, 0);
  self->region.double_player_nodes[0] = FUN_00109304(self, DAT_003a6290, 0);

  if (self->region.single_player != 0) {
    self->region.single_player_nodes[1] =
        FUN_00109304(self, DAT_003a6284, 1);
    self->region.single_player_nodes[1]->field_60 = 258.0f;
  } else {
    self->region.double_player_nodes[1] =
        FUN_00109304(self, DAT_003a6290, 1);
    self->region.double_player_nodes[2] =
        FUN_00109304(self, DAT_003a6290, 2);
    self->region.double_player_nodes[3] =
        FUN_00109304(self, DAT_003a6290, 3);
    self->region.double_player_nodes[1]->field_60 = 102.0f;
    if (DAT_003f39a8 == 0x3e || DAT_003f39a8 == 0x12) {
      self->region.double_player_nodes[2]->field_60 = 245.0f;
      self->region.double_player_nodes[3]->field_60 = 347.0f;
    } else {
      self->region.double_player_nodes[2]->field_60 = 260.0f;
      self->region.double_player_nodes[3]->field_60 = 362.0f;
    }
  }

  FUN_00108dac(self);
  self->region.key_controls[0] = 0;
  self->region.key_controls[1] = 0;
  self->region.key_controls[2] = 0;
  self->region.key_controls[3] = 0;

  if (self->region.key_assign_node != 0) {
    node = FUN_00108124(self->region.key_assign_node, DAT_003a629c);
    self->field_58 = node->child;
    self->region.key_controls[0] =
        FUN_00108124(self->region.key_assign_node, DAT_003a62a8);
    node = FUN_00108124(self->region.key_assign_node, DAT_003a62b0);
    self->region.key_controls[1] = static_cast<UiNode *>(node->child);
    self->region.key_controls[2] =
        FUN_00108124(self->region.key_assign_node, DAT_003a62b8);
    self->region.key_controls[3] =
        FUN_00108124(self->region.key_assign_node, DAT_003a62c0);
    self->region.settings_data = 0;
  } else {
    self->region.settings_data = 0;
  }

  node = FUN_00108124(self->region.title_node, DAT_003a62c8);
  if (node != 0) {
    item = static_cast<SceneMenuItem *>(node->child);
    self->region.settings_data = item;
    item->field_f8 = DAT_003ea8e8 + 0x20;
    item->field_138 = 1;
    FUN_00113a50(item);
    self->region.settings_data->set((int)0x80000000);
    menu_group = self->region.title_node;
  } else {
    menu_group = self->region.title_node;
  }
  self->region.title_controls[0] =
      FUN_00108124(menu_group, DAT_003a62d4);
  self->region.title_controls[1] =
      FUN_00108124(self->region.title_node, DAT_003a62e0);
  self->region.title_controls[2] =
      FUN_00108124(self->region.title_node, DAT_003a62ec);
  self->region.title_controls[3] =
      FUN_00108124(self->region.title_node, DAT_003a62f8);

  FUN_00265cd4(&self->region.owner_table[0][0],
               self->region.single_player,
               self->region.single_player_nodes,
               self->region.double_player_nodes);

  if (self->region.command_node != 0) {
    self->region.command_controls[0] =
        FUN_00108124(self->region.command_node, DAT_003a6304);
    self->region.command_controls[1] =
        FUN_00108124(self->region.command_node, DAT_003a6310);
    self->region.command_controls[2] =
        FUN_00108124(self->region.command_node, DAT_003a631c);
    self->region.command_controls[3] =
        FUN_00108124(self->region.command_node, DAT_003a6328);

    int selected = (!DAT_003eaaf6 &&
        (DAT_003e1e04 == 0 || DAT_003e1e04->unk178 != 0)) ? 1 : 0;
    node = FUN_00108124(self->region.command_node, DAT_003a6334);
    node->unk24 = node->unk28 + selected;
    self->region.command_info =
        FUN_00108124(self->region.command_node, DAT_003a6340);
    menu_group = self->region.handicap_node;
  } else {
    menu_group = self->region.handicap_node;
  }

  if (menu_group != 0) {
    self->region.handicap_controls[0] =
        FUN_00108124(menu_group, DAT_003a634c);
    self->region.handicap_controls[1] =
        FUN_00108124(self->region.handicap_node, DAT_003a6358);
    self->region.handicap_controls[2] =
        FUN_00108124(self->region.handicap_node, DAT_003a6364);
    self->region.handicap_controls[3] =
        FUN_00108124(self->region.handicap_node, DAT_003a6370);
    self->region.handicap_controls[4] =
        FUN_00108124(self->region.handicap_node, DAT_003a637c);
    self->region.handicap_controls[5] =
        FUN_00108124(self->region.handicap_node, DAT_003a6388);
    self->region.handicap_controls[6] =
        FUN_00108124(self->region.handicap_node, DAT_003a6394);
    self->region.handicap_controls[7] =
        FUN_00108124(self->region.handicap_node, DAT_003a639c);
    self->region.handicap_controls[8] =
        FUN_00108124(self->region.handicap_node, DAT_003a63a4);
    self->region.handicap_info_value =
        self->region.handicap_controls[6]->unk24;
    node = FUN_00108124(self->region.handicap_node, DAT_003a63ac);
    int selected = node->unk24 + 1;
    node = FUN_00108124(self->region.handicap_node, DAT_003a63b8);
    node->unk24 = selected;
    node->unk28 = selected;
  }
  return self;
}
