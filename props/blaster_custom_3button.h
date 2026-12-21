// Three-button custom blaster prop.
// Fire = trigger; Mode = mode/preset; Reload = dedicated reload.
// Clash clears a jam.

#ifndef PROPS_BLASTER_CUSTOM_3BUTTON_H
#define PROPS_BLASTER_CUSTOM_3BUTTON_H

#include "blaster_custom_common.h"

#undef PROP_TYPE
#define PROP_TYPE BlasterCustom3Button

class BlasterCustom3Button : public BlasterCustomBase {
public:
  const char* name() override { return "BlasterCustom3Button"; }

  void Clash(bool stab, float strength) override {
    // Same jam-clearing behavior as the two-button variant.
    ClearJam();
  }
};

#endif
