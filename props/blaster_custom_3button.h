// Three-button custom blaster prop.
// Fire = trigger; Mode = mode/preset; Reload = dedicated reload.
// Clash retains the stock unjam action.

#ifndef PROPS_BLASTER_CUSTOM_3BUTTON_H
#define PROPS_BLASTER_CUSTOM_3BUTTON_H

#include "blaster_custom_common.h"

#undef PROP_TYPE
#define PROP_TYPE BlasterCustom3Button

class BlasterCustom3Button : public BlasterCustomBase {
public:
  const char* name() override { return "BlasterCustom3Button"; }
};

#endif
