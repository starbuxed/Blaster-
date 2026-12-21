// Two-button custom blaster prop.
// Fire = trigger; Mode = mode/preset; hold Mode = reload.
// Clash clears a jam, matching the stock blaster prop behavior.

#ifndef PROPS_BLASTER_CUSTOM_2BUTTON_H
#define PROPS_BLASTER_CUSTOM_2BUTTON_H

#include "blaster_custom_common.h"

#undef PROP_TYPE
#define PROP_TYPE BlasterCustom2Button

class BlasterCustom2Button : public BlasterCustomBase {
public:
  const char* name() override { return "BlasterCustom2Button"; }

  void Clash(bool stab, float strength) override {
    // Clash is reserved for clearing a jam, not reloading.
    ClearJam();
  }
};

#endif
