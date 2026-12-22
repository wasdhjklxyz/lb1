// batman/unk_004aed90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x004aed90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004aed90(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct World004afd60;
struct LevelFlags004afd60 {
  u32 b0 : 3;
  u32 terrain : 1; // 0x8
  u32 b4 : 6;
  u32 status : 1; // 0x400
  u32 b11 : 21;
};
struct LevelData004afd60 {
  u8 pad0[0x64];
  union {
    i32 flags; // 0x64
    LevelFlags004afd60 bits;
  };
  u8 pad68[0x74 - 0x68];
  void (*update_early)(World004afd60 *); // 0x74
  u8 pad78[0x7c - 0x78];
  void (*always_update)(World004afd60 *); // 0x7c
  u8 pad80[0x90 - 0x80];
  u8 display[0xab - 0x90]; // 0x90
  i8 area_index;           // 0xab
};
struct AreaData004aee90 {
  u8 pad0[0x7c];
  u32 b0 : 1; // 0x7c
  u32 ending : 1;
  u32 b2 : 4;
  u32 hub : 1; // 0x40
  u32 b7 : 25;
  u8 pad80[0xbc - 0x80];
};
struct DebrisEntry004aee90 {
  i32 effect;
  u8 pad4[0x14 - 4];
};
struct DebrisSys004aee90 {
  u8 pad0[8];
  DebrisEntry004aee90 *entries; // 0x8
};
struct Parallax004afd60 {
  u8 pad0[0x10];
  u8 special[0xe]; // 0x10
  u8 active;       // 0x1e
};
struct Obj00656ce0 {
  void Unk_00656db0();
  void Unk_00656f60();
};
struct World004afd60 {
  u8 pad0[0x124];
  i32 area_index; // 0x124
  u8 pad128[0x12c - 0x128];
  LevelData004afd60 *current_level; // 0x12c
  AreaData004aee90 *area;           // 0x130
  u8 pad134[0x138 - 0x134];
  DebrisSys004aee90 *game_debris_sys; // 0x138
  u8 pad13c[0x140 - 0x13c];
  void *current_gscn; // 0x140
  u8 pad144[0x2968 - 0x144];
  struct GAMEANIMSYS *game_anim_sys; // 0x2968
  u8 pad296c[0x2af4 - 0x296c];
  void *rtl_set; // 0x2af4
  u8 pad2af8[0x2b04 - 0x2af8];
  Parallax004afd60 *parallax; // 0x2b04
  u8 pad2b08[0x2b0c - 0x2b08];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  struct GIZFLOW *giz_flow;     // 0x2b10
  u8 pad2b14[0x2bec - 0x2b14];
  void *f2bec; // 0x2bec
  u8 pad2bf0[0x2bf8 - 0x2bf0];
  void *ai_sys; // 0x2bf8
  u8 pad2bfc[0x4780 - 0x2bfc];
  void *ai_path_cnx_control_sys; // 0x4780
  u8 pad4784[0x51c4 - 0x4784];
  void *pulses_sys; // 0x51c4
  u8 pad51c8[0x528c - 0x51c8];
  void *f528c; // 0x528c
  u8 pad5290[0x52f0 - 0x5290];
  struct TRAFFICANIMSYS_s *trafficanim_sys; // 0x52f0
  u8 *f52f4;                                // 0x52f4
  u8 pad52f8[0x5300 - 0x52f8];
  struct List00430f60 *f5300; // 0x5300
  u8 pad5304[0x53a0 - 0x5304];
  void *f53a0; // 0x53a0
  u8 pad53a4[0x53b4 - 0x53a4];
  Obj00656ce0 *f53b4; // 0x53b4
};
struct GameThings004afd60 {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void f3();
  virtual void f4();
  virtual void f5();
  virtual void f6();
  virtual void f7();
  virtual void ProcessThings(void *p);
  virtual void RenderThings(void *p);
};

struct Pad004aee90 {
  void *bound_pad; // 0x0
  u8 pad4[0x40 - 4];
  u8 rumble[0x60 - 0x40]; // 0x40
};
struct Object004aee90 {
  u8 pad0[0x19c];
  f32 lower_position[3]; // 0x19c
  u8 pad1a8[0x1fc - 0x1a8];
  u32 b0 : 7; // 0x1fc
  u32 active : 1;
  u32 b8 : 24;
  u8 pad200[0x24c - 0x200];
  i8 player_index; // 0x24c
  u8 pad24d[0xb88 - 0x24d];
  struct COINPACKET_s *coin_packet; // 0xb88
  u8 padb8c[0x112c - 0xb8c];
  Pad004aee90 *pad; // 0x112c
};
struct ProcessData004aee90 {
  f32 frame_time;
  i32 paused;
  void **pads;
  i32 controller_count;
};
struct Options004aee90 {
  u8 rumble[2];
  u8 dolby_surround : 1; // 0x2
  u8 b1 : 7;
};
struct GameSave004aee90 {
  u8 pad0[4];
  Options004aee90 options; // 0x4
  u8 pad7[0x7be4 - 7];
  f32 game_time; // 0x7be4
};
struct Menu004aee90 {
  i16 menu;
  u16 pad2;
  u32 pad4[(0xe0 - 4) / 4];
};
struct MenuInfo004aee90 {
  i32 id;
  u32 pad4[(0x1c - 4) / 4];
};
struct Mtx004aee90 {
  f32 m[16];
};
struct NuCam004aee90 {
  Mtx004aee90 mtx;
};
struct GameCam004aee90 {
  u8 pad0[0xb8];
  Mtx004aee90 render_mtx; // 0xb8
};
struct Cut004aee90 {
  u8 pad0[0x50];
  u32 b0 : 17; // 0x50
  u32 giz_flow : 1;
  u32 b18 : 14;
};
struct Mission004aee90 {
  u8 pad0[0xc];
  i32 state; // 0xc
};
struct FADETYPE {
  i32 type;
};
struct FadeSystem {
  i32 SetFade(FADETYPE const &type, u32 frames);
  void SetStage(char stage);
  i32 f0;
  f32 fade; // 0x4
  u8 pad8[0x30 - 8];
  i32 pending_type; // 0x30
};

struct FogWorld_unk;
struct Unk005a46b0Obj;
struct WorldView140;
struct Unk0060efa0Obj;
struct WORLDINFO_s;
struct BoltWorld_s;
struct MiniKitWorld;
struct nuhspecial_s;
struct RIPPLE_SET;
struct SHADOWMTL_s;
struct Unk714e50Params;
struct nuvec_s;
struct menu_s;
struct GAMECAMERA_s;
struct NUCAMERA;
struct CHEAT_s;
struct Ai446990Sys;
struct Ai447fb0System;
struct Unk004b3560Pad;
struct Unk431ac0Ctr;
struct SockOwnerView;
struct Unk5a08a0Obj;
struct MusicOptions005a0af0;
struct CutWorld;
struct NuWVec;
struct FadePos;
struct RtlUpdView;
struct Unk639100Sys;
struct Unk5f3630Set;
struct Unk5e30f0World;
struct BDSYS_s;
struct SpecialSfxWorld;
struct RUMBLE_PACKET_RESOURCE;
struct LEVEL_SFX_PULSE;
struct Unk0060ef10Obj;
struct List00632480;
struct Unk6425e0Obj;
struct WorldView005c9920;
struct GameTimingWorld;
struct LEVEL_DISPLAY_unk;

// GLOBAL: LEGOBATMAN 0x00940f44
extern i32 g_unk00940f44;
// GLOBAL: LEGOBATMAN 0x00acd9a0
extern f32 g_unk00acd9a0[2];
// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
// GLOBAL: LEGOBATMAN 0x00ad7400
extern i32 memcard_autosaveenabled;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x009c5a10
extern i32 g_unk009c5a10;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LevelData004afd60 *g_unk00aca89c;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x00a97bb4
extern i32 (*g_unk00a97bb4)(World004afd60 *world);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00acb788
extern i32 g_unk00acb788;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69e4
extern Menu004aee90 g_unk00ad69e4[];
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MenuInfo004aee90 g_unk0099e4e0[];
// GLOBAL: LEGOBATMAN 0x00ad19e0
extern Mission004aee90 *g_unk00ad19e0;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Object004aee90 *Player[8];
// GLOBAL: LEGOBATMAN 0x00a96388
extern Pad004aee90 g_unk00a96388[2];
// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x009c59f0
extern Options004aee90 g_unk009c59f0;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GameSave004aee90 *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GameCam004aee90 *GameCam;
// GLOBAL: LEGOBATMAN 0x00a96128
extern NuCam004aee90 *pNuCam;
// GLOBAL: LEGOBATMAN 0x009cca68
extern i32 g_unk009cca68;
// GLOBAL: LEGOBATMAN 0x009c59d4
extern i32 g_unk009c59d4;
// GLOBAL: LEGOBATMAN 0x009c59d8
extern f32 g_unk009c59d8;
// GLOBAL: LEGOBATMAN 0x00acb71c
extern Cut004aee90 *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x00960894
extern World004afd60 *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00a97bac
extern f32 g_unk00a97bac;
// GLOBAL: LEGOBATMAN 0x00a97bb0
extern f32 g_unk00a97bb0;
// GLOBAL: LEGOBATMAN 0x00ad10b8
extern i32 g_unk00ad10b8;
// GLOBAL: LEGOBATMAN 0x00aca6b4
extern i32 g_unk00aca6b4;
// GLOBAL: LEGOBATMAN 0x00937260
extern char g_unk00937260[];
// GLOBAL: LEGOBATMAN 0x009c3500
extern f32 g_unk009c3500;
// GLOBAL: LEGOBATMAN 0x00ac73a8
extern i32 g_unk00ac73a8;
// GLOBAL: LEGOBATMAN 0x00aca1e4
extern f32 brickimpactwait;
// GLOBAL: LEGOBATMAN 0x009c8f30
extern f32 g_unk009c8f30;
// GLOBAL: LEGOBATMAN 0x009cb094
extern f32 g_unk009cb094;
// GLOBAL: LEGOBATMAN 0x00a95da4
extern f32 chattersfxwait;
// GLOBAL: LEGOBATMAN 0x009c5b30
extern f32 g_unk009c5b30;
// GLOBAL: LEGOBATMAN 0x009c5b34
extern f32 g_unk009c5b34;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AreaData004aee90 *g_unk00aca554;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 g_unk00ab0898;
// GLOBAL: LEGOBATMAN 0x00acb6c0
extern i32 g_unk00acb6c0;
// GLOBAL: LEGOBATMAN 0x009441a4
extern i32 (*g_unk009441a4)(void);
// GLOBAL: LEGOBATMAN 0x009441a0
extern i32 (*g_unk009441a0)(void);

void UpdateFrameCounters(void);
void PortalDoors_Update(WORLDINFO_s *world);
void FUN_006eab80(i32 v);
void GameAISysStartFrame(Ai446990Sys *system);
void FUN_0048e060(void);
void DoInput(WORLDINFO_s *world);
i32 MenuAutosaveBusyCheck(void);
menu_s *NewMenu(i32 menu_id, i32 menu_y, i32 unused);
void PauseGame(i32 pad_index);
void Unk_00535a80(i32 dolby_surround, i32 a);
void FUN_005360e0();
void UpdateLevelSfx(WORLDINFO_s *world, i32 paused);
void Unk_00535b90(void *pad0, void *pad1);
void Unk_00535b80(f32 frame_time);
void SoundUpdate(f32 frame_time);
void ProcessMusicChanges(Unk5a08a0Obj *level, MusicOptions005a0af0 *options);
void SetUnk009a7284(f32 v);
void SetUnk009a6dd8(u16 v);
void SetUnk029f3f84(i32 v);
void FUN_006f1e80(NUCAMERA *cam);
void FUN_004b3560(Unk004b3560Pad *pad, i32 check_buttons);
void UpdateCoinPacket(COINPACKET_s *packet, i32 active, i32 player_index);
void FUN_005836a0(i32 a);
void rtlFrameUpdate(f32 frame_time);
void SetTexAnimSignals(void);
void CutScenes_Start(CutWorld *world);
void CutScenes_Update(CutWorld *world, i32 arg);
f32 FUN_00431b90(Unk431ac0Ctr *c);
void SockSlotsFixup(SockOwnerView *owner);
void TerrainPlatformOldUpdate(void);
void ProcessGizFlow(GIZFLOW *system, f32 delta_time);
void FUN_00448540(Ai447fb0System *system);
void FUN_00738160(void *scene, f32 delta);
void GameAnimSys_Update(GAMEANIMSYS *system);
void edanimUpdateObjects(f32 elapsed);
void NuWindUpdateArray(NuWVec **positions);
void NuFadeObjUpdateArray(FadePos **positions);
void FUN_0058e6f0(RtlUpdView *view, f32 v);
void FUN_006391b0(Unk639100Sys *sys);
void FUN_006374f0(i32 a, i32 b);
void Unk_005f3630(Unk5f3630Set *set);
void FUN_005e3410(Unk5e30f0World *w);
void FUN_00602830(World004afd60 *world);
void FUN_006595f0(TRAFFICANIMSYS_s *system);
void FUN_00658990(BDSYS_s *sys);
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void PartsRunCallback_005845c0(f32 frame_time);
extern "C" void TerrainPlatformNewUpdate(void);
void UpdateSpecialSfx(SpecialSfxWorld *world);
void Teleports_ClearE8(WORLDINFO_s *world);
void FUN_005f0420(void);
void FUN_0043acd0(void);
void UpdateGameObjects(WORLDINFO_s *world);
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
void ResetShoveSystem(void);
i32 Cheat_IsOn(CHEAT_s *cheat);
void FloorTarget_Update(void);
void FUN_006428f0(i32 flag, f32 s);
void FUN_0066cfc0(WORLDINFO_s *world);
void Pulses_Update(LEVEL_SFX_PULSE *system);
void FUN_005d6000(void *world);
void FUN_00410fe0(char *pl);
void UpdateCables();
void FUN_0060ef10(Unk0060ef10Obj *obj);
void FUN_005ec120(World004afd60 *world);
void UpdateParts(f32 time);
void UpdateExplosions(void);
void FUN_006381c0(i32 effect0, i32 effect1, i32 count);
void UpdateRepeatSfx(void);
void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void FUN_00632480(List00632480 *list, f32 blend);
void FUN_0065ed40(char *obj);
void FUN_00430ff0(List00430f60 *l, f32 dt);
void UpdateRadios();
void FUN_005d5360(f32 elapsed);
void Cheats_Update(void);
void FUN_004396c0(void);
void UpdateRippleSet(RIPPLE_SET *set);
void FUN_006425e0(Unk6425e0Obj *o, i32 i);
void SetUnk009a7280(int v);
void FUN_0041a080(GAMECAMERA_s *camera);
void GameObjectToCameraDistances();
void SetCameraMatrices(void);
void FUN_005d7ee0(f32 dt);
void BackDrop_Update(f32 dt);
void FUN_005c9920(WorldView005c9920 *w);
void FUN_005a5280(void);
void NuTexUnk006e6fa0(float f);
void NuTexUnk006e6ba0();
void FUN_005a1100(GameTimingWorld *world, f32 *game_time);
void FUN_004dbe70(void);
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours);
void NeedScreenGrab(i32 needed);

// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 g_unk00acb714;
// GLOBAL: LEGOBATMAN 0x00acb798
extern i32 g_unk00acb798;
// GLOBAL: LEGOBATMAN 0x00a97ce0
extern i32 g_unk00a97ce0[2];
// GLOBAL: LEGOBATMAN 0x00ab093c
extern i32 Paused;
// GLOBAL: LEGOBATMAN 0x00ab0944
extern i32 g_unk00ab0944;
// GLOBAL: LEGOBATMAN 0x00ab0888
extern i32 g_unk00ab0888;
// GLOBAL: LEGOBATMAN 0x00a97d30
extern i32 g_unk00a97d30;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x009cabc0
extern u8 g_unk009cabc0[];
// GLOBAL: LEGOBATMAN 0x00abe184
extern i32 Grass_Available;
// GLOBAL: LEGOBATMAN 0x00ad2a50
extern GameThings004afd60 *g_unk00ad2a50;
// GLOBAL: LEGOBATMAN 0x00acd7f4
extern SHADOWMTL_s *CharShadowMtl;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LevelData004afd60 *g_unk00aca8a8;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LevelData004afd60 *g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x00aca8bc
extern LevelData004afd60 *g_unk00aca8bc;
// GLOBAL: LEGOBATMAN 0x00ad1964
extern u32 g_unk00ad1964;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a97c54
extern f32 MainRenderTime;
// GLOBAL: LEGOBATMAN 0x00acb764
extern i32 g_unk00acb764;
// GLOBAL: LEGOBATMAN 0x009c5b24
extern RIPPLE_SET *g_unk009c5b24;
// GLOBAL: LEGOBATMAN 0x00965850
extern i32 g_unk00965850;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;

void GameFog_Update(FogWorld_unk *world);
void FUN_00409140(void);
void HideAllSpecials(Unk005a46b0Obj *obj);
void SetLevelLights(void *set, f32 scale);
extern "C" void SetSpotLightMode(void);
void FUN_00738df0();
i32 DrawGameObjectsProcess(void);
void SetShadowLight(void);
extern "C" void NuRndrBeginScene(i32 hint);
void SetUnk029f2d6c(Unk714e50Params *p);
void SpeedBlur_Update(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha);
void EnableShadowMapRendering(i32 v);
void DrawParts(i32 keep_offscreen);
void ResetShadowMapRendering(void);
void DrawGameObjects();
void Grabber_Draw(WORLDINFO_s *world);
void FUN_005aabd0(char *world);
void FUN_0062d160(void);
void FUN_004d6360(void);
void FUN_0062d440(void);
u8 IsScreenGrabNeeded(void);
void FUN_005a4780(nuhspecial_s *sp);
void FUN_005c82d0(WorldView140 *w);
void FUN_0060efa0(Unk0060efa0Obj *obj);
void DrawFaders(WORLDINFO_s *world);
void FUN_005d7fe0(void);
void Bolts_Draw(BoltWorld_s *world);
void Unk_005f6ea0(void);
void FUN_005ffe80();
void FUN_00417720(void);
void FUN_005d6870();
void FUN_0040f070(void);
void FUN_00659770(TRAFFICANIMSYS_s *sys);
void Unk00658dc0(u8 *obj);
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time);
void FUN_00431190(List00430f60 *l);
void SpecialMiniKits_Draw(MiniKitWorld *world);
void FUN_00665610(void);
void CutScene_DrawGizmos(char *world);
void FUN_005a4700(char *obj);
void NuWindDraw(void);
void NuFadeObjDraw(void);
void FUN_0061b7f0(char *w);
void FUN_0071de90(i32 material);
void FUN_007228d0(i32 paused);
void ScreenSpecialsDrawJitter(f32 alpha, i32 flag);
void Unk_006ed480(void);
void Unk_SetGlobal_00560b50(i32 v);
void DrawRippleSet(RIPPLE_SET *set);
void Unk004374c0(World004afd60 *world);
void FUN_0063f0f0(void);
void TextNoOp(void);
void FUN_00439fd0(void *view);
void Unk_0058cbf0(void);
void NuRndrEndScene(void);
void FUN_0063faa0(i32 paused);
void NuRndrFx(i32 paused, nuvec_s *position);
void UpdateDebrisRenderStackPriority(void);
void SortDebrisRenderStack(void);
void DebrisDraw(i32 unused, i32 pass);
void FUN_00737e10(i32 v);
void FUN_0057f3e0(void);
void Unk004198d0(void);

// FUNCTION: LEGOBATMAN 0x004aee90
static __declspec(noinline) void NuMainUpdateFrame(World004afd60 *world,
                                                   i32 *frame_flag) {
  Object004aee90 *object;
  LevelData004afd60 *level;
  i32 i;
  void (*callback)(World004afd60 *);
  void *wind_objects[8];
  void *pads[2];
  ProcessData004aee90 packet;

  UpdateFrameCounters();
  PortalDoors_Update((WORLDINFO_s *)world);
  FUN_006eab80(g_unk00940f44);
  if (Paused == 0) {
    GameAISysStartFrame((Ai446990Sys *)world->ai_sys);
  }
  g_unk00acd9a0[1] = 0.0f;
  g_unk00acd9a0[0] = 0.0f;
  g_unk009608a0 = -1;
  FUN_0048e060();
  DoInput((WORLDINFO_s *)world);
  if (memcard_autosaveenabled != 0 && memcard_autosavedisabled != 0 &&
      (world == 0 || world->area == 0 || !world->area->ending) &&
      g_unk009c5a10 == 0 && g_unk00aca89c == 0 && g_unk00a97d6c.fade == 0.0f &&
      g_unk009cabf4 == 0 && (g_unk00a97bb4 == 0 || g_unk00a97bb4(world) == 0)) {
    if (g_unk00acb714 == 0 && MiniCutCam == 0 && g_unk00acb788 == 0) {
      if (g_unk00ad69e4[g_unk0099e384].menu != -1) {
        if (MenuAutosaveBusyCheck() == 0 &&
            g_unk0099e4e0[g_unk00ad69e4[g_unk0099e384].menu].id != 1 &&
            g_unk0099e4e0[g_unk00ad69e4[g_unk0099e384].menu].id != 4) {
          NewMenu(0x3f3, 0, -1);
        } else {
          memcard_autosavedisabled = 0;
          memcard_autosaveenabled = 0;
        }
      } else if (world != 0 && world->current_level->bits.status) {
        if (g_unk00ad19e0->state == 0xb) {
          NewMenu(0x3f3, 0, -1);
        }
      } else if (Paused == 0) {
        for (i = 0; i < 2; ++i) {
          object = Player[i];
          if (object != 0 && object->active) {
            PauseGame(object->pad - g_unk00a96388);
            break;
          }
        }
      }
    }
  }
  pads[0] = g_unk00a96388[0].bound_pad;
  pads[1] = g_unk00a96388[1].bound_pad;
  packet.frame_time = FRAMETIME;
  packet.paused = Paused;
  packet.pads = pads;
  packet.controller_count = 2;
  g_unk00ad2a50->ProcessThings(&packet);
  if (g_unk00a28b4c == 0) {
    if (Paused != 0 && g_unk00ad69e4[g_unk0099e384].menu == 4) {
      Unk_00535a80(g_unk009c59f0.dolby_surround, 0);
    } else {
      Unk_00535a80(g_unk009c59cc->options.dolby_surround, 0);
    }
    FUN_005360e0();
    UpdateLevelSfx((WORLDINFO_s *)world, Paused);
    Unk_00535b90(g_unk009c59cc->options.rumble[0] != 0 && Player[0] != 0 &&
                         Player[0]->active
                     ? Player[0]->pad->bound_pad
                     : 0,
                 g_unk009c59cc->options.rumble[1] != 0 && Player[1] != 0 &&
                         Player[1]->active
                     ? Player[1]->pad->bound_pad
                     : 0);
    Unk_00535b80(FRAMETIME);
    SoundUpdate(FRAMETIME);
    ProcessMusicChanges((Unk5a08a0Obj *)world->current_level,
                        (MusicOptions005a0af0 *)&g_unk009c59cc->options);
  }
  for (i = 0; i < 8; ++i) {
    if (Player[i] != 0) {
      wind_objects[i] = &Player[i]->lower_position;
    } else {
      wind_objects[i] = 0;
    }
  }
  if (Paused != 0 && g_unk00a97d30 == 0 && !IsScreenGrabNeeded()) {
    SetUnk009a7284(0.0f);
    SetUnk009a6dd8(2);
    SetUnk029f3f84(1);
    pNuCam->mtx = GameCam->render_mtx;
    FUN_006f1e80((NUCAMERA *)pNuCam);
    FUN_004b3560((Unk004b3560Pad *)g_unk00a96388, 1);
    for (i = 0; i < 2; ++i) {
      object = Player[i];
      if (object != 0) {
        UpdateCoinPacket(object->coin_packet, object->active,
                         object->player_index);
      }
    }
    FUN_005836a0(1);
  } else {
    SetUnk029f3f84(0);
    rtlFrameUpdate(FRAMETIME);
    g_unk009cca68 = 0;
    SetTexAnimSignals();
    SetUnk009a6dd8(0xffff);
    CutScenes_Start((CutWorld *)world);
    CutScenes_Update((CutWorld *)world, Paused != 0 && !IsScreenGrabNeeded());
    FUN_00431b90((Unk431ac0Ctr *)&g_unk009c59d4);
    SockSlotsFixup((SockOwnerView *)world);
    if (world->current_level->bits.terrain) {
      TerrainPlatformOldUpdate();
    }
    if (world->giz_flow != 0 &&
        (g_unk00acb71c == 0 || g_unk00acb71c->giz_flow)) {
      ProcessGizFlow(world->giz_flow, FRAMETIME);
    }
    if (world->ai_path_cnx_control_sys != 0) {
      FUN_00448540((Ai447fb0System *)world->ai_path_cnx_control_sys);
    }
    if (world->current_gscn != 0) {
      FUN_00738160(world->current_gscn, FRAMETIME * 60.0f);
    }
    GameAnimSys_Update(world->game_anim_sys);
    edanimUpdateObjects(FRAMETIME);
    if (Grass_Available != 0) {
      NuWindUpdateArray((NuWVec **)wind_objects);
      NuFadeObjUpdateArray((FadePos **)wind_objects);
    }
    FUN_0058e6f0((RtlUpdView *)world->rtl_set, FRAMETIME);
    FUN_006391b0((Unk639100Sys *)world->f2bec);
    FUN_006374f0(-1, -1);
    Unk_005f3630((Unk5f3630Set *)g_unk00960894->f53a0);
    FUN_005e3410((Unk5e30f0World *)world);
    FUN_00602830(world);
    FUN_006595f0(world->trafficanim_sys);
    FUN_00658990((BDSYS_s *)world->f52f4);
    GizmoSysEarlyUpdate(world->gizmo_sys, world, FRAMETIME);
    PartsRunCallback_005845c0(FRAMETIME);
    callback = world->current_level->update_early;
    if (callback != 0) {
      callback(world);
    }
    if (world->current_level->bits.terrain) {
      TerrainPlatformNewUpdate();
    }
    UpdateSpecialSfx((SpecialSfxWorld *)world);
    Teleports_ClearE8((WORLDINFO_s *)world);
    FUN_005f0420();
    if (g_unk00a97bac > 0.0f) {
      g_unk00a97bac -= FRAMETIME;
    }
    if (g_unk00a97bb0 > 0.0f) {
      g_unk00a97bb0 -= FRAMETIME;
    }
    g_unk00ad10b8 = 0;
    g_unk00aca6b4 = 0;
    if (g_unk00acb714 == 0) {
      FUN_0043acd0();
      UpdateGameObjects((WORLDINFO_s *)world);
    } else {
      for (i = 0; i < 8; ++i) {
        object = Player[i];
        if (object != 0 && object->active && object->pad->bound_pad != 0) {
          UpdateRumble((RUMBLE_PACKET_RESOURCE *)object->pad->rumble);
        }
      }
    }
    ResetShoveSystem();
    if (g_unk00acb714 == 0) {
      if (Cheat_IsOn((CHEAT_s *)g_unk00937260) == 0) {
        g_unk009c59d8 = 0.0f;
      }
      FloorTarget_Update();
      FUN_006428f0(g_unk00ac73a8, g_unk009c3500);
      FUN_0066cfc0((WORLDINFO_s *)world);
      Pulses_Update((LEVEL_SFX_PULSE *)world->pulses_sys);
      FUN_005d6000(world);
      FUN_00410fe0((char *)world);
      UpdateCables();
      FUN_0060ef10((Unk0060ef10Obj *)world);
      FUN_005ec120(world);
      UpdateParts(FRAMETIME);
      if (brickimpactwait > 0.0f) {
        brickimpactwait -= FRAMETIME;
      }
      if (g_unk009c8f30 > 0.0f) {
        g_unk009c8f30 -= FRAMETIME;
      }
      if (g_unk009cb094 > 0.0f) {
        g_unk009cb094 -= FRAMETIME;
      }
      if (chattersfxwait > 0.0f) {
        chattersfxwait -= FRAMETIME;
      }
      if (g_unk009c5b30 > 0.0f) {
        g_unk009c5b30 -= FRAMETIME;
      }
      if (g_unk009c5b34 > 0.0f) {
        g_unk009c5b34 -= FRAMETIME;
      }
      UpdateExplosions();
      FUN_006381c0(world->game_debris_sys->entries[20].effect,
                   world->game_debris_sys->entries[21].effect, 180);
      UpdateRepeatSfx();
      GizmoSysLateUpdate(world->gizmo_sys, world, FRAMETIME);
      FUN_00632480((List00632480 *)world->f528c, FRAMETIME);
      FUN_0065ed40((char *)world);
      FUN_00430ff0(world->f5300, FRAMETIME);
      UpdateRadios();
      FUN_005d5360(FRAMETIME);
      Cheats_Update();
    }
    if (world->f53b4 != 0) {
      world->f53b4->Unk_00656db0();
    }
    FUN_004b3560((Unk004b3560Pad *)g_unk00a96388, 1);
    FUN_005836a0(0);
    if (g_unk00acb714 == 0) {
      FUN_004396c0();
    }
    UpdateRippleSet(g_unk009c5b24);
    FUN_006425e0((Unk6425e0Obj *)world, 0x3e);
    SetUnk009a7284(1.0f);
    SetUnk009a7280(0xffff);
    FUN_0041a080((GAMECAMERA_s *)GameCam);
    GameObjectToCameraDistances();
    SetCameraMatrices();
    if (g_unk00acb714 == 0) {
      FUN_005d7ee0(FRAMETIME);
    }
    if ((world->area != 0 && world->area->hub) ||
        world->current_level == g_unk00aca8a8 ||
        world->current_level == g_unk00aca8bc ||
        world->current_level->bits.status ||
        world->current_level == g_unk00aca8c0) {
      BackDrop_Update(FRAMETIME);
    }
  }
  callback = world->current_level->always_update;
  if (callback != 0) {
    callback(world);
  }
  FUN_005c9920((WorldView005c9920 *)world);
  FUN_005a5280();
  if (Paused != 0 && g_unk009cabf4 == 0) {
    NuTexUnk006e6fa0(0.0f);
  } else {
    NuTexUnk006e6fa0(FRAMETIME / (1.0f / 60.0f));
  }
  NuTexUnk006e6ba0();
  FUN_005a1100((GameTimingWorld *)world, &g_unk009c59cc->game_time);
  FUN_004dbe70();
  *frame_flag = 0;
  GameDisplaySettings((LEVEL_DISPLAY_unk *)world->current_level->display,
                      g_unk00a97ce0);
  if ((g_unk009c5a10 == 0 && g_unk00aca89c == 0) ||
      g_unk00a97d6c.fade != 0.0f) {
    return;
  }
  level = world->current_level;
  if (level != 0 && level->bits.status &&
      (g_unk00aca89c->flags & 0x1000000) == 0 &&
      g_unk00aca89c->area_index != -1 &&
      !g_unk00aca554[g_unk00aca89c->area_index].ending) {
    g_unk00a97d6c.fade = 1.0f;
    NeedScreenGrab(0);
    return;
  }
  if (g_unk00a97d6c.pending_type == -1 ||
      (g_unk00aca89c != 0 && g_unk00960894->current_level != g_unk00aca89c)) {
    FADETYPE fade_type;

    if ((g_unk00960894->current_level != 0 && g_unk00aca89c != 0 &&
         g_unk00960894->current_level != g_unk00aca89c &&
         (g_unk00aca89c == g_unk00aca8a8 ||
          g_unk00960894->current_level == g_unk00aca8a8 ||
          g_unk00aca89c == g_unk00aca8c0 ||
          (g_unk00ab0898 != 0 && g_unk00960894->current_level->bits.status &&
           g_unk00aca554[g_unk00aca89c->area_index].ending)) &&
         g_unk00acb6c0 == 0) ||
        (g_unk00aca89c != 0 &&
         g_unk00aca89c->area_index != g_unk00960894->area_index &&
         (g_unk00ab0898 == 0 || g_unk00960894->area->ending) &&
         g_unk00acb6c0 == 0)) {
      fade_type.type = g_unk009441a4();
      g_unk00a97d6c.SetFade(fade_type, 0);
    } else {
      fade_type.type = g_unk009441a0();
      g_unk00a97d6c.SetFade(fade_type, 0);
    }
  }
  g_unk00a97d6c.SetStage(2);
}

// FUNCTION: LEGOBATMAN 0x004afd60
static __declspec(noinline) void NuMainRenderWorld(World004afd60 *world) {
  GameFog_Update((FogWorld_unk *)world);
  FUN_00409140();
  HideAllSpecials((Unk005a46b0Obj *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  SetSpotLightMode();
  FUN_00738df0();
  if (g_unk00acb714 == 0) {
    DrawGameObjectsProcess();
  }
  SetShadowLight();
  NuRndrBeginScene(1);
  SetUnk029f2d6c((Unk714e50Params *)g_unk009cabc0);
  SpeedBlur_Update();
  if (g_unk00a97ce0[0] == g_unk00a97ce0[1]) {
    NuRndrClear(0x1f00, g_unk00a97ce0[0], 1.0f);
  } else {
    NuRndrGradClear(0xf00, g_unk00a97ce0[0], g_unk00a97ce0[1], 1.0f);
  }
  if (g_unk00acb714 == 0) {
    EnableShadowMapRendering(0);
    DrawParts(Paused);
    ResetShadowMapRendering();
    if (g_unk00acb714 == 0) {
      DrawGameObjects();
    }
  }
  Grabber_Draw((WORLDINFO_s *)world);
  FUN_005aabd0((char *)world);
  SetLevelLights(world->rtl_set, 1.0f);
  if (g_unk009cabf4 == 0 && (Paused == 0 || g_unk00ab0944 != 0) &&
      g_unk00acb714 == 0) {
    FUN_0062d160();
    FUN_004d6360();
  }
  if (g_unk00acb714 == 0) {
    FUN_0062d440();
  }
  i32 paused = g_unk00a97d30 != 0 ? g_unk00ab0888 : Paused;
  if (IsScreenGrabNeeded()) {
    paused = 0;
  }
  if ((g_unk00acb714 == 0 || g_unk00acb798 != 0) && world->parallax->active) {
    FUN_005a4780((nuhspecial_s *)world->parallax->special);
  }
  if (g_unk00acb714 == 0) {
    FUN_005c82d0((WorldView140 *)world);
    FUN_0060efa0((Unk0060efa0Obj *)world);
    DrawFaders((WORLDINFO_s *)world);
    FUN_005d7fe0();
    Bolts_Draw((BoltWorld_s *)world);
    Unk_005f6ea0();
    FUN_005ffe80();
    FUN_00417720();
    FUN_005d6870();
    FUN_0040f070();
    FUN_00659770(world->trafficanim_sys);
    Unk00658dc0(world->f52f4);
    GizmoSysDraw(world->gizmo_sys, world, FRAMETIME);
    FUN_00431190(world->f5300);
    SpecialMiniKits_Draw((MiniKitWorld *)world);
    FUN_00665610();
  } else {
    CutScene_DrawGizmos((char *)world);
  }
  if (world->f53b4 != 0) {
    world->f53b4->Unk_00656f60();
  }
  FUN_005a4700((char *)world);
  if (Grass_Available != 0) {
    NuWindDraw();
    NuFadeObjDraw();
  }
  g_unk00ad2a50->RenderThings(0);
  FUN_0061b7f0((char *)world);
  FUN_0071de90((i32)CharShadowMtl);
  FUN_007228d0(paused);
  if (world->current_level == g_unk00aca8a8 ||
      (world->current_level->flags & 0x400) != 0 ||
      world->current_level == g_unk00aca8c0 ||
      (world->current_level == g_unk00aca8bc && (g_unk00ad1964 & 0x400) != 0)) {
    ScreenSpecialsDrawJitter(1.0f, 0);
  }
  if (MainRenderTime != 1.0f) {
    ScreenSpecialsDrawJitter(1.0f - MainRenderTime, 0);
  }
  Unk_006ed480();
  Unk_SetGlobal_00560b50(g_unk00acb764);
  DrawRippleSet(g_unk009c5b24);
  Unk004374c0(world);
  FUN_0063f0f0();
  TextNoOp();
  if (g_unk00965850 != 0) {
    FUN_00439fd0((void *)paused);
  }
  Unk_0058cbf0();
  NuRndrEndScene();
  FUN_0063faa0(Paused);
  NuRndrFx(paused, &plr_lastpos);
  NuRndrBeginScene(1);
  UpdateDebrisRenderStackPriority();
  SortDebrisRenderStack();
  DebrisDraw(g_unk009cabf4 ^ paused, 1);
  DebrisDraw(g_unk009cabf4 ^ paused, 0);
  FUN_00737e10(0);
  FUN_0057f3e0();
  if (g_unk00a97d30 == 0) {
    Unk004198d0();
  }
}

// Stands in for the unmatched caller.
void Unk_StandIn_004afd60(World004afd60 *world) { NuMainRenderWorld(world); }

// Keeps NuMainUpdateFrame alive and static until its caller (0x004b0ab0) is in
// this file.
void Unk_InlineUser_004aee90(World004afd60 *world, i32 *frame_flag) {
  NuMainUpdateFrame(world, frame_flag);
}
