#pragma once
// gameapi/fade_unk.h: the screen fade classes (RTTI FadeBase, Fade, ...).
// Their ctors, dtors, GetFadeType and deleting dtors come out in
// screen_unk.cpp, which defines the fade globals; the rest is in
// unk_006710a0.cpp. SpinWipe stands above StillScreen for that order.
// GetFadeType values from the PC vtables.

#include "../nu2api/nucore/common.h"
#include "fadesys_unk.h"
#include <stddef.h>

class FadeBase {
  public:
    FadeBase() : info(NULL) {
    }

    virtual ~FadeBase() {
    }

    virtual void Init(FADEINFO_s *info) = 0;
    virtual void InitFade() = 0;
    virtual void UpdateFade() = 0;
    virtual void DrawFade() = 0;
    virtual i32 GetFadeType() const = 0;

    FADEINFO_s *info; // 0x04
};

class Fade : public FadeBase {
  public:
    Fade() {
    }

    virtual ~Fade() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 0;
    }
};

class BlackWipe : public FadeBase {
  public:
    BlackWipe() {
    }

    virtual ~BlackWipe() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 1;
    }
};

class StillScreenWipe : public FadeBase {
  public:
    StillScreenWipe() {
    }

    virtual ~StillScreenWipe() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 2;
    }
};

class CrossFade : public FadeBase {
  public:
    CrossFade() {
    }

    virtual ~CrossFade() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 5;
    }
};

class BlackCrossFade : public FadeBase {
  public:
    BlackCrossFade() {
    }

    virtual ~BlackCrossFade() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 6;
    }
};

class SpinWipe : public FadeBase {
  public:
    SpinWipe() {
    }

    virtual ~SpinWipe() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 4;
    }
};

class StillScreen : public FadeBase {
  public:
    StillScreen() {
    }

    virtual ~StillScreen() {
    }

    virtual void Init(FADEINFO_s *info);
    virtual void InitFade();
    virtual void UpdateFade();
    virtual void DrawFade();

    virtual i32 GetFadeType() const {
        return 3;
    }
};
