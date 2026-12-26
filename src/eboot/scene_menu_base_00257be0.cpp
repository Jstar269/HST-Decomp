/* HSTMATCH module=EBOOT.BIN start=0x00257be0 end=0x00258180 symbol=FUN_00257be0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/scene_menu_base.h"
#include "hst/screen_obj.h"

extern "C" {
extern u8 DAT_00309380;
extern u8 DAT_00309968;
extern SceneConfig_00257be0 *DAT_003386c8;
extern ScreenEnv *DAT_00338ac4;
extern char *DAT_003415a8;
extern int DAT_0034a678;
extern u8 DAT_003417be;
extern u8 DAT_0034179c;

extern const char DAT_002fd6a0[];
extern const char DAT_002fd6a8[];
extern const char DAT_002fd6ac[];
extern const char DAT_002fd6b8[];
extern const char DAT_002fd6c0[];
extern const char DAT_002fd6c8[];
extern const char DAT_002fd6d4[];
extern const char DAT_002fd6dc[];
extern const char DAT_002fd6e8[];
extern const char DAT_002fd6f4[];
extern const char DAT_002fd700[];
extern const char DAT_002fd708[];
extern const char DAT_002fd710[];
extern const char DAT_002fd718[];
extern const char DAT_002fd720[];
extern const char DAT_002fd72c[];
extern const char DAT_002fd738[];
extern const char DAT_002fd744[];
extern const char DAT_002fd750[];
extern const char DAT_002fd75c[];
extern const char DAT_002fd768[];
extern const char DAT_002fd774[];
extern const char DAT_002fd780[];
extern const char DAT_002fd78c[];
extern const char DAT_002fd798[];
extern const char DAT_002fd7a4[];
extern const char DAT_002fd7b0[];
extern const char DAT_002fd7bc[];
extern const char DAT_002fd7c8[];
extern const char DAT_002fd7d4[];
extern const char DAT_002fd7e0[];
extern const char DAT_002fd7ec[];
extern const char DAT_002fd7f4[];
extern const char DAT_002fd7fc[];
extern const char DAT_002fd804[];
extern const char DAT_002fd810[];

extern void *FUN_00102e38(void *);
extern void FUN_00253afc(void *);
extern void FUN_000007f4(void *, void (*)(void), void (*)(void), int, int);
extern void FUN_0008cea4(void);
extern void FUN_0008d72c(void);
extern void FUN_001b2fb8(void *);
extern void FUN_00104118(void *, void *, int);
extern SceneMenuGroup *FUN_001039d8(void *, const char *, int);
extern UiNode *FUN_001026b8(void *, const char *);
extern void FUN_00103480(void *);
extern void FUN_0010d4a8(SceneMenuItem *);
extern void FUN_00255824(UiNode **, u8, SceneMenuGroup **, SceneMenuGroup **);
}

extern "C" SceneMenuBase *FUN_00257be0(SceneMenuBase *self, void *argument)
{
  int player_count;
  SceneMenuGroup *menu_group;
  UiNode *node;
  SceneMenuItem *item;

  FUN_00102e38(self);
  self->finder.vtable = &DAT_00309380;
  self->field_54 = 0;
  self->field_55 = 0;
  self->field_58 = 0;
  self->finder.vtable = &DAT_00309968;
  FUN_00253afc(self->component_60);
  self->region.ready = 1;
  self->region.active_game = DAT_003386c8->game;
  self->region.field_6e8 = 0;
  FUN_000007f4(&self->entries[0][0], FUN_0008cea4, FUN_0008d72c, 0x458, 4);
  FUN_001b2fb8(&DAT_0034179c);
  self->region.single_player =
      self->region.active_game->mode == 0;
  if (self->region.single_player != 0) {
    player_count = 2;
  } else {
    player_count = 4;
  }
  self->region.player_count_minus_one = player_count - 1;
  FUN_00104118(self, argument, 0);

  self->region.title_node = FUN_001039d8(self, DAT_002fd6a0, 0);
  self->region.key_assign_node = FUN_001039d8(self, DAT_002fd6a8, 0);
  if (self->region.key_assign_node == 0) {
    self->region.key_assign_node = FUN_001039d8(self, DAT_002fd6ac, 0);
  }
  self->region.command_node = FUN_001039d8(self, DAT_002fd6b8, 0);
  self->region.doubles_node = FUN_001039d8(self, DAT_002fd6c0, 0);
  self->region.handicap_node = FUN_001039d8(self, DAT_002fd6c8, 0);
  self->region.banner_node = FUN_001039d8(self, DAT_002fd6d4, 0);
  self->region.single_player_nodes[0] = FUN_001039d8(self, DAT_002fd6dc, 0);
  self->region.double_player_nodes[0] = FUN_001039d8(self, DAT_002fd6e8, 0);

  if (self->region.single_player != 0) {
    self->region.single_player_nodes[1] =
        FUN_001039d8(self, DAT_002fd6dc, 1);
    self->region.single_player_nodes[1]->field_60 = 258.0f;
  } else {
    self->region.double_player_nodes[1] =
        FUN_001039d8(self, DAT_002fd6e8, 1);
    self->region.double_player_nodes[2] =
        FUN_001039d8(self, DAT_002fd6e8, 2);
    self->region.double_player_nodes[3] =
        FUN_001039d8(self, DAT_002fd6e8, 3);
    self->region.double_player_nodes[1]->field_60 = 102.0f;
    if (DAT_0034a678 == 0x3e || DAT_0034a678 == 0x12) {
      self->region.double_player_nodes[2]->field_60 = 245.0f;
      self->region.double_player_nodes[3]->field_60 = 347.0f;
    } else {
      self->region.double_player_nodes[2]->field_60 = 260.0f;
      self->region.double_player_nodes[3]->field_60 = 362.0f;
    }
  }

  FUN_00103480(self);
  self->region.key_controls[0] = 0;
  self->region.key_controls[1] = 0;
  self->region.key_controls[2] = 0;
  self->region.key_controls[3] = 0;

  if (self->region.key_assign_node != 0) {
    node = FUN_001026b8(self->region.key_assign_node, DAT_002fd6f4);
    self->field_58 = node->child;
    self->region.key_controls[0] =
        FUN_001026b8(self->region.key_assign_node, DAT_002fd700);
    node = FUN_001026b8(self->region.key_assign_node, DAT_002fd708);
    self->region.key_controls[1] = static_cast<UiNode *>(node->child);
    self->region.key_controls[2] =
        FUN_001026b8(self->region.key_assign_node, DAT_002fd710);
    self->region.key_controls[3] =
        FUN_001026b8(self->region.key_assign_node, DAT_002fd718);
    self->region.settings_data = 0;
  } else {
    self->region.settings_data = 0;
  }

  node = FUN_001026b8(self->region.title_node, DAT_002fd720);
  if (node != 0) {
    item = static_cast<SceneMenuItem *>(node->child);
    self->region.settings_data = item;
    item->field_f8 = DAT_003415a8 + 0x20;
    item->field_138 = 1;
    FUN_0010d4a8(item);
    self->region.settings_data->set((int)0x80000000);
    menu_group = self->region.title_node;
  } else {
    menu_group = self->region.title_node;
  }
  self->region.title_controls[0] =
      FUN_001026b8(menu_group, DAT_002fd72c);
  self->region.title_controls[1] =
      FUN_001026b8(self->region.title_node, DAT_002fd738);
  self->region.title_controls[2] =
      FUN_001026b8(self->region.title_node, DAT_002fd744);
  self->region.title_controls[3] =
      FUN_001026b8(self->region.title_node, DAT_002fd750);

  FUN_00255824(&self->region.owner_table[0][0],
               self->region.single_player,
               self->region.single_player_nodes,
               self->region.double_player_nodes);

  if (self->region.command_node != 0) {
    self->region.command_controls[0] =
        FUN_001026b8(self->region.command_node, DAT_002fd75c);
    self->region.command_controls[1] =
        FUN_001026b8(self->region.command_node, DAT_002fd768);
    self->region.command_controls[2] =
        FUN_001026b8(self->region.command_node, DAT_002fd774);
    self->region.command_controls[3] =
        FUN_001026b8(self->region.command_node, DAT_002fd780);

    int selected = (!DAT_003417be &&
        (DAT_00338ac4 == 0 || DAT_00338ac4->unk178 != 0)) ? 1 : 0;
    node = FUN_001026b8(self->region.command_node, DAT_002fd78c);
    node->unk24 = node->unk28 + selected;
    self->region.command_info =
        FUN_001026b8(self->region.command_node, DAT_002fd798);
    menu_group = self->region.handicap_node;
  } else {
    menu_group = self->region.handicap_node;
  }

  if (menu_group != 0) {
    self->region.handicap_controls[0] =
        FUN_001026b8(menu_group, DAT_002fd7a4);
    self->region.handicap_controls[1] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7b0);
    self->region.handicap_controls[2] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7bc);
    self->region.handicap_controls[3] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7c8);
    self->region.handicap_controls[4] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7d4);
    self->region.handicap_controls[5] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7e0);
    self->region.handicap_controls[6] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7ec);
    self->region.handicap_controls[7] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7f4);
    self->region.handicap_controls[8] =
        FUN_001026b8(self->region.handicap_node, DAT_002fd7fc);
    self->region.handicap_info_value =
        self->region.handicap_controls[6]->unk24;
    node = FUN_001026b8(self->region.handicap_node, DAT_002fd804);
    int selected = node->unk24 + 1;
    node = FUN_001026b8(self->region.handicap_node, DAT_002fd810);
    node->unk24 = selected;
    node->unk28 = selected;
  }
  return self;
}
