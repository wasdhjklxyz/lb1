#pragma once
// Character animation queries defined in apiobject_unk.cpp. The packet and
// model types are only forward-declared here; callers cast their own views
// (MoveAnimPacket, MoveModel, ...) to these, as C++ mangles the pointer types.

#include "../nu2api/nucore/common.h"

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;

// 0x59b3c0
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
// 0x59b570
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
// 0x59b5e0
void AnimListFrameArray(CHARACTERMODEL_s *model, i32 animation, f32 *frames);
