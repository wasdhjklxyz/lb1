// gameapi/edtools, file unknown (just before edspecial.cpp's anchor at
// 0x79e570): EdRefSpecialObject (saga edtoolsall.cpp).

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edref_unk.h"
#include <stddef.h>
#include <string.h>

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

// saga: SpecialObject; only the special is evidenced.
struct EDSPECIALOBJECT_s {
  u8 pad00[0x18];
  nuhspecial_s special; // 0x18
};

void NuSpecialClear(nuhspecial_s *special) throw();
i32 NuSpecialGetCollision(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 on);

struct EdRefSpecialObject : EdRef {
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079e2d0
void EdRefSpecialObject::GetMemberData(void *object, i32 type, void *data,
                                       i32 size) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    *(nuhspecial_s *)data = special_object->special;
    break;
  case (i32)0x8000000a:
    *(i32 *)data = NuSpecialGetVisibilityFn(&special_object->special);
    break;
  case (i32)0x8000000b:
    *(i32 *)data = NuSpecialGetCollision(&special_object->special);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079e350
void EdRefSpecialObject::SetMemberData(void *object, i32 type, void *data,
                                       i32 size, i16 *changed) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    special_object->special = *(nuhspecial_s *)data;
    break;
  case (i32)0x8000000a:
    NuSpecialSetVisibility(&special_object->special, *(i32 *)data);
    break;
  case (i32)0x8000000b:
    NuSpecialSetCollision(&special_object->special, *(i32 *)data);
    break;
  }
}

// Types for the editor classes below (saga edlevelall.cpp / edlevelall.h);
// LB1's layouts, from the disassembly. Placeable is private to this file: its
// led_file is a byte here.
struct VuVec { // size 0x10
  union {
    struct {
      f32 x;
      f32 y;
      f32 z;
    };
    NUVEC xyz;
  };
  f32 w;
};

struct VuMtx {
  NUMTX matrix;
};

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *next;
  T *previous;
};

template <class T> class CSList {
public:
  CSList() : first(NULL), last(NULL), count(0) {}
  T *First();
  T *Last();
  void Clear() {
    last = NULL;
    first = NULL;
    count = 0;
  }
  void InsertBefore(T *entry, T *position);
  void InsertAfter(T *entry, T *position);
  void Remove(T *entry);
  i32 Count();

  T *first;
  T *last;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x02a125bf
char Placeable_CurrentLedFile;

struct EdString { // size 0x4
  char *data;     // 0x0
  EdString() : data(NULL) {}
};

class Placeable { // size 0x18
public:
  i16 scene_id;    // 0x04
  u8 led_file;     // 0x06
  i32 attributes;  // 0x08
  EdString name;   // 0x0c
  EdString params; // 0x10
  u32 reserved_14; // 0x14

  Placeable()
      : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0),
        reserved_14(0) {}
  virtual ~Placeable();
  virtual Placeable *Clone(i32) const { return NULL; }
};

class SpecialObject : public Placeable { // size 0x24
public:
  __forceinline SpecialObject() { NuSpecialClear(&special); }
  nuhspecial_s special; // 0x18
};

class SceneObject : public SpecialObject { // size 0x2c
public:
  SceneObject();
  virtual ~SceneObject();
  i32 editor_owned; // 0x24
  i32 hidden;       // 0x28
};

template <class T> void CSList<T>::Remove(T *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

// GLOBAL: LEGOBATMAN 0x02a126cd
extern u8 g_unk02a126cd; // saga: theLevelEditor.destroying_objects

class SceneInstance : public SceneObject, public CSListLink<SceneInstance> {
public:
  SceneInstance();
  __declspec(align(16)) VuMtx initial_transform; // 0x40
  VuMtx current_transform;                       // 0x80
  i32 visibility;                                // 0xc0
};

struct SceneInstanceList : public CSList<SceneInstance> {};

class SceneObjectHelper {
public:
  virtual ~SceneObjectHelper();
  virtual void DestroyObject(void *object, i32 flags);
  u32 unknown_04; // 0x04
  i32 scene_id;   // 0x08
  u32 unknown_0c[(0x148 - 0xc) / 4];
  SceneInstanceList owned; // 0x148
};

// GLOBAL: LEGOBATMAN 0x009a9350
extern SceneObjectHelper theSceneObjectHelper;
// GLOBAL: LEGOBATMAN 0x00969630
extern NUMTX g_unk00969630;

// FUNCTION: LEGOBATMAN 0x0079e3d0
SceneObject::SceneObject() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 0;
}

// FUNCTION: LEGOBATMAN 0x0079e430
SceneInstance::SceneInstance() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 1;
  NuMtxCopyInline(&initial_transform.matrix.m00, &g_unk00969630.m00);
  NuMtxCopyInline(&current_transform.matrix.m00, &g_unk00969630.m00);
  visibility = 1;
}

// FUNCTION: LEGOBATMAN 0x0079eac0
void SceneObjectHelper::DestroyObject(void *object, i32) {
  SceneInstance *instance = (SceneInstance *)object;
  g_unk02a126cd = 1;
  if (instance->editor_owned == 0) {
    return;
  }
  owned.Remove(instance);
  delete instance;
}

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

#define EDSPLINE_FILE                                                          \
  ((i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\edlevel\\"        \
         "edspline.cpp")

class SplineObject;

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineKnot", 0);
  }

  SplineKnot() { led_file = Placeable_CurrentLedFile; }

  __declspec(align(16)) VuVec position; // 0x10
  VuVec in_tangent;                     // 0x20
  VuVec out_tangent;                    // 0x30
  SplineObject *spline;                 // 0x40
  i16 led_file;                         // 0x44
};

struct SplineKnotList : public CSList<SplineKnot> {
  ~SplineKnotList() throw();
};

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
public:
  SplinePointBlock();
  SplinePointBlock(i32 requested_capacity);
  virtual ~SplinePointBlock();

  i32 capacity;    // 0x0c
  i32 point_count; // 0x10
  VuVec *points;   // 0x14
};

struct SplinePointList : public CSList<SplinePointBlock> {
  void AddPoint(VuVec &point);
  void Clear();
};

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control);
void BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control,
                   VuVec &end, VuVec &second_control, f32 t);

class SplineObject { // size unknown
public:
  u32 unknown_00[6];      // 0x00
  SplineObject *next;     // 0x18
  SplineObject *previous; // 0x1c
  SplineKnotList knots;   // 0x20
  SplinePointList points; // 0x2c
  u32 unknown_38[6];      // 0x38
  f32 step;               // 0x50
  f32 height;             // 0x54
  i32 drop;               // 0x58
  i32 closed;             // 0x5c

  void DropPoint(VuVec &point) {
    if (drop != 0) {
      __declspec(align(16)) VuVec start;
      start.x = point.x;
      start.y = point.y;
      start.z = point.z;
      point.y = start.y - 10.0;
    }
  }

  void GenBezierPoints();
  void GenLinearPoints();
  void ReverseKnots();
};

// Editor streams (saga edlevelall.h); LB1's EdStream is 0x24 bytes.
struct MemoryBuffer { // size 0x10
  VARIPTR *position;  // 0x0
  VARIPTR *end;       // 0x4
  u32 used;           // 0x8
  u32 remaining;      // 0xc

  void *Allocate(u32 size) {
    void *allocation = NULL;
    if (size < end->addr - position->addr) {
      position->addr = (position->addr + 15) & ~15;
      allocation = position->void_ptr;
      position->addr += size;
      memset(allocation, 0, size);
      used += size;
      remaining -= size;
    }
    return allocation;
  }
};

class EdStream { // size 0x24
public:
  virtual ~EdStream() {}
  virtual i32 Eat(i32, i32) = 0;
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
  // Overloaded virtuals are laid out in reverse declaration order.
  virtual i32 SerialiseString(char *text, i32 count) = 0;
  virtual i32 SerialiseString(char **text) = 0;
  virtual i32 SerialiseString(char **text, i32 count) = 0;
  virtual char const *BeginBlock(char const *name) = 0;
  virtual void EndBlock() = 0;

  i32 version;                    // 0x04
  i32 mode;                       // 0x08
  i32 swap_endianness;            // 0x0c
  i32 led_file;                   // 0x10
  MemoryBuffer *memory_buffer;    // 0x14
  MemoryBuffer *secondary_buffer; // 0x18
  i32 flags;                      // 0x1c
  u32 unknown_20;                 // 0x20
};

class EdOutputStream : public EdStream {
public:
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

class EdInputStream : public EdStream {
public:
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

// EdMessage / EdTrace: 0x7958f0 takes strings, 0x7958e0 nothing; both are
// cdecl and empty in the release build.
void Unk007958f0(char *a, ...);
void Unk007958e0(...);

template <class T, i32 N> class EdStack {
public:
  EdStack() {
    EdStack *stack = this;
    if (stack != NULL) {
      stack->count = 0;
    }
  }
  i32 Count() { return count; }
  void Push(T item) {
    if (count < N) {
      items[count++] = item;
    } else {
      Unk007958e0();
    }
  }
  T Pop() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[--count];
  }
  T &Top() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[count - 1];
  }

  T items[N];
  i32 count;
};

class EdFileOutputStream : public EdOutputStream {
public:
  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();

  EdStack<i32, 8> block_positions; // 0x24
  i32 file;                        // 0x48
};

class EdFileInputStream : public EdInputStream {
public:
  struct Block { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
  };

  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();
  void Open(i32 handle);

  EdStack<Block, 8> blocks; // 0x24
  char block_names[256];    // 0x88
  i32 name_length;          // 0x188
  Block pending_block;      // 0x18c
  i32 pending;              // 0x198
  i32 file;                 // 0x19c
};

i32 NuFilePos(i32 file);
__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

struct EdRefAttribute : EdRef {
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
};

struct EdMember { // size 0x8
  void *object;
  EdRefAttribute *reference;
};

struct EdClass;

struct EdClass { // size 0x18
  char *name;
  i32 flags;
  CSList<EdRef> members;
  void *object_interface;

  i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
  void SerialiseObject(EdStream &stream, void *object);
};

struct ClassObject { // size 0xc
  EdClass *ed_class;
  void *object;
  EdRefAttribute *reference;

  i32 GetAttributeData(i32 attribute, i32 requested_type, void *data,
                       i32 data_size);
};

struct SplineObjectList : public CSList<SplineObject> {};

struct SplineHelper { // size 0x18
  void *vtable;
  EdClass *object_class;
  SplineObjectList objects; // 0x08
  i32 auto_generate_points; // 0x14

  void SerialiseObject(EdStream &stream, void *object);
};

struct KnotHelper { // size 0x14
  void *vtable;
  EdClass *object_class;

  void *GetNextObject(void *current);
};

// GLOBAL: LEGOBATMAN 0x009a94b4
extern SplineHelper theSplineHelper;
// GLOBAL: LEGOBATMAN 0x009a94d0
extern KnotHelper theKnotHelper;

// FUNCTION: LEGOBATMAN 0x0079ebe0
SplinePointBlock::SplinePointBlock() {
  capacity = 16;
  points = (VuVec *)g_unk02a125cc->Alloc(capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x105);
}

// FUNCTION: LEGOBATMAN 0x0079ec90
SplinePointBlock::SplinePointBlock(i32 requested_capacity) {
  capacity = requested_capacity;
  points = (VuVec *)g_unk02a125cc->Alloc(requested_capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x10b);
}

// FUNCTION: LEGOBATMAN 0x0079eea0
void SplinePointList::Clear() {
  SplinePointBlock *next;
  for (SplinePointBlock *block = first; block != NULL; block = next) {
    next = block->next;
    if (block->capacity == 16) {
      Remove(block);
      delete block;
    } else {
      block->point_count = 0;
    }
  }
}

// STUB: LEGOBATMAN 0x0079ef50
void SplineObject::ReverseKnots() {
  SplineKnotList reversed;
  reversed.count = knots.count;
  reversed.first = knots.first;
  reversed.last = knots.last;
  knots.Clear();
  for (SplineKnot *knot = reversed.last; knot != NULL; knot = reversed.last) {
    reversed.Remove(knot);
    knot->previous = knots.last;
    if (knots.last != NULL) {
      knots.last->next = knot;
    }
    knots.last = knot;
    if (knots.first == NULL) {
      knots.first = knot;
    }
    knots.count++;
  }
}

// STUB: LEGOBATMAN 0x0079f030
void SplineObject::GenLinearPoints() {
  points.Clear();
  VuVec point;
  SplineKnot *knot;
  for (knot = knots.first; knot != NULL; knot = knot->next) {
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
  if (closed != 0 && knots.first != NULL) {
    knot = knots.first;
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
}

// STUB: LEGOBATMAN 0x0079f100
void SplineObject::GenBezierPoints() {
  i32 closing = 0;
  points.Clear();
  f32 distance = 0.0f;
  SplineKnot *start = knots.first;
  if (start == NULL) {
    return;
  }
  SplineKnot *end = start->next;
  while (start != NULL && end != NULL) {
    f32 length = BezierLineLength(start->position, start->out_tangent,
                                  end->position, end->in_tangent);
    for (; distance < length; distance += step) {
      VuVec point;
      BezierLinePos(point, start->position, start->out_tangent, end->position,
                    end->in_tangent, distance);
      DropPoint(point);
      point.y += height;
      points.AddPoint(point);
    }
    distance -= length;
    start = end;
    end = end->next;
    if (closing) {
      return;
    }
    if (end == NULL && closed != 0) {
      end = knots.first;
      closing = 1;
    }
  }
}

#define EDREF_SPLINE_STEP ((i32)0x80000001)
#define EDREF_SPLINE_HEIGHT ((i32)0x80000002)
#define EDREF_SPLINE_DROP ((i32)0x80000003)
#define EDREF_SPLINE_CLOSED ((i32)0x80000004)

// EdRef::GetMemberData (0x79d600), visible here so it is inlined.
inline void EdRef::GetMemberData(void *object, i32 requested_type, void *data,
                                 i32 data_size) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(data, member, type_size);
  }
}

struct EdRefSpline : EdRef {
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079f590
void EdRefSpline::GetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    *static_cast<f32 *>(data) = spline->step;
    break;
  case EDREF_SPLINE_HEIGHT:
    *static_cast<f32 *>(data) = spline->height;
    break;
  case EDREF_SPLINE_DROP:
    *static_cast<i32 *>(data) = spline->drop != 0;
    break;
  case EDREF_SPLINE_CLOSED:
    *static_cast<i32 *>(data) = spline->closed;
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f650
void EdRefSpline::SetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size, i16 *) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    spline->step = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_HEIGHT:
    spline->height = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_DROP:
    spline->drop = *static_cast<i32 *>(data) != 0;
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_CLOSED:
    spline->closed = *static_cast<i32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079fc50
void SplineHelper::SerialiseObject(EdStream &stream, void *object) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  i32 knot_count;
  if (stream.mode == 2) {
    knot_count = spline->knots.count;
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (SplineKnot *knot = spline->knots.first; knot != NULL;
         knot = knot->next) {
      theKnotHelper.object_class->SerialiseObject(stream, knot);
    }
  }
  if (stream.mode == 1) {
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (i32 index = 0; index < knot_count; index++) {
      SplineKnot *knot = new SplineKnot;
      theKnotHelper.object_class->SerialiseObject(stream, knot);
      if (knot != NULL) {
        knot->spline = spline;
        knot->next = NULL;
        knot->previous = spline->knots.last;
        if (spline->knots.last != NULL) {
          spline->knots.last->next = knot;
        }
        spline->knots.last = knot;
        if (spline->knots.first == NULL) {
          spline->knots.first = knot;
        }
        spline->knots.count++;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ffc0
void *KnotHelper::GetNextObject(void *current) {
  SplineKnot *next = NULL;
  if (current == NULL) {
    for (SplineObject *spline = theSplineHelper.objects.first; spline != NULL;
         spline = spline->next) {
      if (spline->knots.count != 0) {
        return spline->knots.first;
      }
    }
  } else {
    next = static_cast<SplineKnot *>(current)->next;
    if (next == NULL) {
      for (SplineObject *spline =
               static_cast<SplineKnot *>(current)->spline->next;
           spline != NULL; spline = spline->next) {
        if (spline->knots.count != 0) {
          return spline->knots.first;
        }
      }
      return NULL;
    }
  }
  return next;
}

// STUB: LEGOBATMAN 0x007a00d0
i32 EdInputStream::SerialiseString(char *text, i32 count) {
  i32 length;
  char buffer[256];
  SerialiseBuffer(&length, sizeof(length), 1);
  if (length > count) {
    SerialiseBuffer(buffer, 1, sizeof(buffer));
    NuStrNCpy(text, buffer, count);
    text[count - 1] = 0;
    Unk007958f0(buffer, text);
    return count;
  }
  return SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0170
i32 EdInputStream::SerialiseString(char **text) {
  i32 length;
  SerialiseBuffer(&length, sizeof(length), 1);
  char *allocation = (char *)secondary_buffer->Allocate(length);
  *text = allocation;
  return SerialiseBuffer(allocation, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a01e0
i32 EdOutputStream::SerialiseString(char *text, i32) {
  i32 length;
  i32 written;
  if (text == NULL) {
    text = (char *)"(NULL)";
  }
  length = NuStrLen(text) + 1;
  written = SerialiseBuffer(&length, sizeof(length), 1);
  return written + SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0230
void EdFileInputStream::Open(i32 handle) {
  file = handle;
  version = 0;
  if (BeginBlock("StreamInfo")) {
    SerialiseBuffer(&version, sizeof(version), 1);
    EndBlock();
  }
  if (version != 6) {
    Unk007958f0((char *)version, 6);
  }
}

// STUB: LEGOBATMAN 0x007a0290
char const *EdFileInputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  char *block_name;
  if (blocks.Count() > 0) {
    Block &parent = blocks.Top();
    if (position >= parent.position + parent.size) {
      Unk007958f0(block_names + parent.name_offset);
      return NULL;
    }
  }
  if (!pending) {
    pending_block.position = position;
    pending_block.name_offset = name_length;
    pending = 1;
    SerialiseBuffer(&pending_block.size, sizeof(pending_block.size), 1);
    block_name = block_names + name_length;
    SerialiseString(block_name, sizeof(block_names) - name_length);
    name_length += NuStrLen(block_name) + 1;
  } else {
    block_name = block_names + pending_block.name_offset;
  }
  if (name != NULL && NuStrICmp(name, block_name)) {
    Unk007958f0((char *)name, block_name);
    return NULL;
  }
  blocks.Push(pending_block);
  pending = 0;
  return block_name;
}

// STUB: LEGOBATMAN 0x007a03f0
void EdFileInputStream::EndBlock() {
  Block block = blocks.Pop();
  i32 end = block.position + block.size;
  if (NuFilePos(file) != end) {
    NuFileSeek(file, end, 0);
  }
  name_length = block.name_offset;
}

// FUNCTION: LEGOBATMAN 0x007a04a0
char const *EdFileOutputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  if (block_positions.count < 8) {
    block_positions.items[block_positions.count++] = position;
  } else {
    Unk007958e0();
  }
  SerialiseBuffer(&position, sizeof(position), 1);
  SerialiseString((char *)name, 0);
  return name;
}

// STUB: LEGOBATMAN 0x007a06f0
i32 ClassObject::GetAttributeData(i32 attribute, i32 requested_type, void *data,
                                  i32 data_size) {
  EdMember member;
  if (reference != NULL &&
      reference->GetAttributeData(object, attribute, requested_type, data,
                                  data_size)) {
    return 1;
  }
  if (ed_class->FindMember(&member, object, attribute, 1)) {
    return member.reference->GetAttributeData(member.object, attribute,
                                              requested_type, data, data_size);
  }
  return 0;
}
