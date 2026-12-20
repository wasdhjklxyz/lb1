// gameapi/edtools, file unknown: EdRef (saga edtoolsall.cpp), between
// edstring.cpp and edspecial.cpp.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "edref_unk.h"
#include "edtools_types.h"

// saga: EdType (0x10 bytes here).
struct EdType {
  char *name;          // 0x0
  i32 size;            // 0x4
  void (*serialise)(); // 0x8
  void (*extra)();     // 0xc
};

// theRegistry's type table.
// GLOBAL: LEGOBATMAN 0x009a9308
extern EdType *g_unk009a9308;
// GLOBAL: LEGOBATMAN 0x009a9328
extern i32 g_unk009a9328;
// GLOBAL: LEGOBATMAN 0x02a125fc
extern i32 g_unk02a125fc; // a type id accepted for g_unk02a12600 (saga: VuVec)
// GLOBAL: LEGOBATMAN 0x02a12600
extern i32 g_unk02a12600; // saga: EdType_NuVec

i32 Unk007958e0(char *a, ...); // empty in the release build

static inline EdType *GetType(i32 id) {
  if (id >= 0 && id < g_unk009a9328)
    return &g_unk009a9308[id];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079d510
void EdRef::CheckType(i32 requested_type) {
  if (requested_type == type_id ||
      (type_id == g_unk02a12600 && requested_type == g_unk02a125fc))
    return;
  EdType *requested = GetType(requested_type);
  EdType *own = GetType(type_id);
  Unk007958e0(requested->name, own->name);
}

// FUNCTION: LEGOBATMAN 0x0079d580
i32 EdRef::GetTypeSize(i32 requested_type, i32 data_size) {
  CheckType(requested_type);
  i32 type_size = size;
  if (type_size <= 0)
    type_size = GetType(type_id)->size;
  if (data_size > 0 && type_size > data_size)
    type_size = Unk007958e0(GetType(type_id)->name, type_size);
  return type_size;
}

// FUNCTION: LEGOBATMAN 0x0079d600
void EdRef::GetMemberData(void *object, i32 requested_type, void *data,
                          i32 data_size) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(data, member, type_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0079d640
void EdRef::SetMemberData(void *object, i32 requested_type, void *data,
                          i32 data_size, i16 *changed) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(member, data, type_size);
  }
}

struct EdTypeAlias {
  char *name;
  char *type_name;
};

// theRegistry (0x009a92f0), only the fields RegisterBaseTypes touches.
struct EdRegistry {
  u8 pad0[0x18];
  EdType *types; // 0x18
  u8 pad1c[4];
  EdTypeAlias *aliases; // 0x20
  u8 pad24[0x38 - 0x24];
  i32 type_count; // 0x38
  u8 pad3c[0x48 - 0x3c];
  i32 alias_count; // 0x48

  void RegisterBaseTypes();
  i32 RegisterType(char *name, i32 size, void (*serialise)(), void (*extra)()) {
    i32 index = type_count++;
    EdType *type = &types[index];
    type->name = name;
    type->size = size;
    type->serialise = serialise;
    type->extra = extra;
    return index;
  }
  void RegisterAlias(char *name, char *type_name) {
    EdTypeAlias *alias = &aliases[alias_count++];
    alias->name = name;
    alias->type_name = type_name;
  }
};

void FUN_0079d240();
void FUN_0079d260();
void FUN_00799230();
void FUN_0079d290();
void FUN_007992a0();
void FUN_0079d2f0();
void FUN_0079d310();
void FUN_00799360();
void FUN_00799380();
void FUN_007993a0();
void FUN_00799300();
void FUN_00799320();
void FUN_00799340();

// GLOBAL: LEGOBATMAN 0x02a125d8
extern i32 g_unk02a125d8;
// GLOBAL: LEGOBATMAN 0x02a125dc
extern i32 g_unk02a125dc;
// GLOBAL: LEGOBATMAN 0x02a125e0
extern i32 g_unk02a125e0;
// GLOBAL: LEGOBATMAN 0x02a125e4
extern i32 g_unk02a125e4;
// GLOBAL: LEGOBATMAN 0x02a125e8
extern i32 g_unk02a125e8;
// GLOBAL: LEGOBATMAN 0x02a125ec
extern i32 g_unk02a125ec;
// GLOBAL: LEGOBATMAN 0x02a125f0
extern i32 g_unk02a125f0;
// GLOBAL: LEGOBATMAN 0x02a125f4
extern i32 g_unk02a125f4;
// GLOBAL: LEGOBATMAN 0x02a125f8
extern i32 g_unk02a125f8;
// GLOBAL: LEGOBATMAN 0x02a12604
extern i32 g_unk02a12604;

// FUNCTION: LEGOBATMAN 0x0079d780
void EdRegistry::RegisterBaseTypes() {
  g_unk02a125d8 = RegisterType("Char", 1, FUN_0079d240, 0);
  g_unk02a125dc = RegisterType("Short", 2, FUN_0079d260, FUN_00799230);
  g_unk02a125e0 = RegisterType("Int", 4, FUN_0079d290, FUN_007992a0);
  g_unk02a125e4 = RegisterType("Int64", 8, FUN_0079d2f0, 0);
  g_unk02a125e8 = RegisterType("Float", 4, FUN_0079d310, 0);
  g_unk02a125ec = RegisterType("Enum", 4, FUN_0079d290, 0);
  g_unk02a125f0 = RegisterType("String", -1, FUN_00799360, 0);
  g_unk02a125f4 = RegisterType("Colour3", 12, FUN_00799380, 0);
  g_unk02a125f8 = RegisterType("NuHSpecial", 12, FUN_007993a0, 0);
  g_unk02a125fc = RegisterType("Vec3", 12, FUN_00799300, 0);
  g_unk02a12600 = RegisterType("Vec4", 16, FUN_00799320, 0);
  g_unk02a12604 = RegisterType("Mtx", 64, FUN_00799340, 0);
  RegisterAlias("NuVec", "Vec3");
  RegisterAlias("VuVec", "Vec4");
  RegisterAlias("NuMtx", "Mtx");
  RegisterAlias("VuMtx", "Mtx");
}

#include <string.h>

#include <stddef.h>

// TCS layout, from saga-pc editor/edlevelall.cpp

// TCS layout, from saga-pc editor/edlevelall.h

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings();
  void AddMenuItems(struct eduimenu_s *menu);
  void Serialise(EdStream &stream);
  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079e200
void EditorSettings::Serialise(EdStream &stream) {
  stream.SerialiseBuffer(&cursor_radius, sizeof(cursor_radius), 1);
  stream.SerialiseBuffer(&snap_terrain, sizeof(snap_terrain), 1);
}
