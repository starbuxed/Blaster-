// Shared custom blaster logic for ProffieOS.
// Target: Proffieboard V2.2; intended for the current ProffieOS blaster API.
// Copy this file into the ProffieOS props/ directory.

#ifndef PROPS_BLASTER_CUSTOM_COMMON_H
#define PROPS_BLASTER_CUSTOM_COMMON_H

#include "blaster.h"
#include "common/config_file.h"

class BlasterCustomConfig : public ConfigFile {
public:
  bool ammo_enabled = true;
  int magazine_capacity = 30;
  int reload_amount = 30;
  bool start_full = true;

  bool mode_single = true;
  bool mode_full_auto = true;
  bool mode_charge = true;
  bool mode_recharge = true;
  bool mode_burst = true;
  bool mode_overload = true;

  int full_auto_rate = 8;
  int charge_min_ms = 250;
  int charge_max_ms = 3000;
  int charge_levels = 5;
  int recharge_cooldown_ms = 2000;
  int burst_count = 3;
  int burst_interval_ms = 150;
  int overload_charge_ms = 5000;
  int overload_cooldown_ms = 10000;
  bool jam_enabled = true;
  int jam_chance_percent = 2;
  bool clip_detection_enabled = true;

  void iterateVariables(VariableOP *op) override {
    CONFIG_VARIABLE2(ammo_enabled, true);
    CONFIG_VARIABLE2(magazine_capacity, 30);
    CONFIG_VARIABLE2(reload_amount, 30);
    CONFIG_VARIABLE2(start_full, true);

    CONFIG_VARIABLE2(mode_single, true);
    CONFIG_VARIABLE2(mode_full_auto, true);
    CONFIG_VARIABLE2(mode_charge, true);
    CONFIG_VARIABLE2(mode_recharge, true);
    CONFIG_VARIABLE2(mode_burst, true);
    CONFIG_VARIABLE2(mode_overload, true);

    CONFIG_VARIABLE2(full_auto_rate, 8);
    CONFIG_VARIABLE2(charge_min_ms, 250);
    CONFIG_VARIABLE2(charge_max_ms, 3000);
    CONFIG_VARIABLE2(charge_levels, 5);
    CONFIG_VARIABLE2(recharge_cooldown_ms, 2000);
    CONFIG_VARIABLE2(burst_count, 3);
    CONFIG_VARIABLE2(burst_interval_ms, 150);
    CONFIG_VARIABLE2(overload_charge_ms, 5000);
    CONFIG_VARIABLE2(overload_cooldown_ms, 10000);
    CONFIG_VARIABLE2(jam_enabled, true);
    CONFIG_VARIABLE2(jam_chance_percent, 2);
    CONFIG_VARIABLE2(clip_detection_enabled, true);
  }

  void Sanitize() {
    if (magazine_capacity < 1) magazine_capacity = 1;
    if (magazine_capacity > 999) magazine_capacity = 999;
    if (reload_amount < 1) reload_amount = magazine_capacity;
    if (reload_amount > magazine_capacity) reload_amount = magazine_capacity;

    if (full_auto_rate < 1) full_auto_rate = 1;
    if (full_auto_rate > 20) full_auto_rate = 20;
    if (charge_min_ms < 0) charge_min_ms = 0;
    if (charge_max_ms < 1) charge_max_ms = 1;
    if (charge_max_ms < charge_min_ms) charge_max_ms = charge_min_ms;
    if (charge_levels < 1) charge_levels = 1;
    if (charge_levels > 10) charge_levels = 10;

    if (recharge_cooldown_ms < 0) recharge_cooldown_ms = 0;
    if (burst_count < 1) burst_count = 1;
    if (burst_count > 20) burst_count = 20;
    if (burst_interval_ms < 20) burst_interval_ms = 20;
    if (overload_charge_ms < 1) overload_charge_ms = 1;
    if (overload_cooldown_ms < 0) overload_cooldown_ms = 0;
    if (jam_chance_percent < 0) jam_chance_percent = 0;
    if (jam_chance_percent > 100) jam_chance_percent = 100;
  }
};

class BlasterCustomBase : public Blaster {
public:
  enum CustomMode {
    CUSTOM_SINGLE,
    CUSTOM_FULL_AUTO,
    CUSTOM_CHARGE,
    CUSTOM_RECHARGE,
    CUSTOM_BURST,
    CUSTOM_OVERLOAD
  };

  BlasterCustomBase() : Blaster() {}

  const char* name() override { return "BlasterCustom"; }

  void Loop() override {
    PropBase::Loop();
    PollNextAction();

    if (!config_loaded_) {
      config_.ReadINIFromRootDir("blaster");
      config_.Sanitize();
      ammo_ = config_.start_full ? config_.magazine_capacity : 0;
      config_loaded_ = true;
      if (!ModeEnabled(mode_)) NextCustomMode();
      PVLOG_NORMAL << "Custom blaster config loaded; ammo=" << ammo_ << "\n";
    }

    const uint32_t now = millis();

    if (trigger_held_ && mode_ == CUSTOM_FULL_AUTO) {
      const uint32_t interval = 1000 / config_.full_auto_rate;
      if (now - last_auto_shot_ >= interval) {
        if (FireOne(false, -1)) last_auto_shot_ = now;
        else trigger_held_ = false;
      }
    }

    if (trigger_held_ && mode_ == CUSTOM_OVERLOAD &&
        !overload_ready_announced_ &&
        static_cast<int32_t>(now - overload_ready_at_) >= 0 &&
        now - trigger_started_ >=
            static_cast<uint32_t>(config_.overload_charge_ms)) {
      // EFFECT_FULL is the stock ready/full sound slot.
      SaberBase::DoEffect(EFFECT_FULL, 0);
      overload_ready_announced_ = true;
    }

    if (burst_remaining_ > 0 &&
        static_cast<int32_t>(now - burst_next_time_) >= 0) {
      if (FireOne(false, -1)) {
        --burst_remaining_;
        burst_next_time_ = now + config_.burst_interval_ms;
      } else {
        burst_remaining_ = 0;
      }
    }
  }

  int GetBulletCount() {
    return config_.ammo_enabled ? ammo_ : -1;
  }

  void Reload() override {
    if (!config_.ammo_enabled) {
      SaberBase::DoEffect(EFFECT_FULL, 0);
      return;
    }
    const int target = ammo_ + config_.reload_amount;
    ammo_ = target > config_.magazine_capacity ?
            config_.magazine_capacity : target;
    shots_fired_ = config_.magazine_capacity - ammo_;
    is_jammed_ = false;
    SaberBase::DoEffect(ammo_ == config_.magazine_capacity ?
                        EFFECT_FULL : EFFECT_RELOAD, 0);
  }

  void ClipOut() override {
    trigger_held_ = false;
    burst_remaining_ = 0;
    if (config_.clip_detection_enabled && config_.ammo_enabled) ammo_ = 0;
    SaberBase::DoEffect(EFFECT_CLIP_OUT, 0);
  }

  void ClipIn() override {
    if (config_.clip_detection_enabled && config_.ammo_enabled) {
      ammo_ = config_.magazine_capacity;
      shots_fired_ = 0;
    }
    is_jammed_ = false;
    SaberBase::DoEffect(EFFECT_CLIP_IN, 0);
  }

  void ClearJam() {
    if (is_jammed_) {
      is_jammed_ = false;
      SaberBase::DoEffect(EFFECT_UNJAM, 0);
    }
  }

  void Clash(bool stab, float strength) override {
    // Three-button layout retains stock clash-to-unjam behavior.
    ClearJam();
  }

  bool Event2(enum BUTTON button, EVENT event, uint32_t modifiers) override {
    switch (EVENTID(button, event, modifiers)) {
      case EVENTID(BUTTON_MODE_SELECT, EVENT_FIRST_SAVED_CLICK_SHORT, MODE_ON):
        NextCustomMode();
        return true;

      case EVENTID(BUTTON_MODE_SELECT, EVENT_HELD_MEDIUM, MODE_ON):
        // Two-button layout: medium hold on Mode reloads.
        Reload();
        return true;

      case EVENTID(BUTTON_MODE_SELECT, EVENT_FIRST_CLICK_LONG, MODE_ON):
        next_preset();
        return true;

      case EVENTID(BUTTON_MODE_SELECT, EVENT_SECOND_CLICK_LONG, MODE_ON):
        previous_preset();
        return true;

      case EVENTID(BUTTON_MODE_SELECT, EVENT_DOUBLE_CLICK, MODE_ON):
        if (is_jammed_) ClearJam();
        else StartOrStopTrack();
        return true;

      case EVENTID(BUTTON_FIRE, EVENT_PRESSED, MODE_ON):
        TriggerPressed();
        return true;

      case EVENTID(BUTTON_FIRE, EVENT_RELEASED, MODE_ON):
        TriggerReleased();
        return true;

      case EVENTID(BUTTON_RELOAD, EVENT_PRESSED, MODE_ON):
        // A click reloads only when the blaster is not jammed.
        if (!is_jammed_) Reload();
        return true;

      case EVENTID(BUTTON_RELOAD, EVENT_HELD_MEDIUM, MODE_ON):
        // A deliberate hold clears a jam on the three-button layout.
        ClearJam();
        return true;
    }

    return Blaster::Event2(button, event, modifiers);
  }

protected:
  BlasterCustomConfig config_;
  bool config_loaded_ = false;
  int ammo_ = 30;
  CustomMode mode_ = CUSTOM_SINGLE;
  bool trigger_held_ = false;
  uint32_t trigger_started_ = 0;
  uint32_t last_auto_shot_ = 0;
  uint32_t recharge_ready_at_ = 0;
  uint32_t overload_ready_at_ = 0;
  uint32_t burst_next_time_ = 0;
  int burst_remaining_ = 0;
  bool overload_ready_announced_ = false;

  bool ModeEnabled(CustomMode m) const {
    switch (m) {
      case CUSTOM_SINGLE: return config_.mode_single;
      case CUSTOM_FULL_AUTO: return config_.mode_full_auto;
      case CUSTOM_CHARGE: return config_.mode_charge;
      case CUSTOM_RECHARGE: return config_.mode_recharge;
      case CUSTOM_BURST: return config_.mode_burst;
      case CUSTOM_OVERLOAD: return config_.mode_overload;
    }
    return false;
  }

  void NextCustomMode() {
    for (int i = 0; i < 6; ++i) {
      mode_ = static_cast<CustomMode>((static_cast<int>(mode_) + 1) % 6);
      if (ModeEnabled(mode_)) {
        PVLOG_NORMAL << "Blaster mode: " << static_cast<int>(mode_) << "\n";
        return;
      }
    }
  }

  bool FireOne(bool overload, int variation) {
    if (is_jammed_) return false;

    if (config_.ammo_enabled && ammo_ <= 0) {
      SaberBase::DoEffect(EFFECT_EMPTY, 0);
      return false;
    }

    if (config_.jam_enabled && config_.jam_chance_percent > 0 &&
        (rand() % 100) < config_.jam_chance_percent) {
      is_jammed_ = true;
      SaberBase::DoEffect(EFFECT_JAM, 0);
      return false;
    }

    if (overload) {
      // range.wav is the stock special-power effect slot used for overload.
      SaberBase::DoEffect(EFFECT_RANGE, 0);
    } else {
      if (variation >= 0 && SFX_blast.files_found() > variation) {
        SFX_blast.Select(variation);
      } else {
        SFX_blast.Select(-1);
      }
      SaberBase::DoEffect(EFFECT_FIRE, 0);
    }

    if (config_.ammo_enabled) --ammo_;
    ++shots_fired_;
    return true;
  }

  void TriggerPressed() {
    trigger_held_ = true;
    trigger_started_ = millis();
    burst_remaining_ = 0;
    overload_ready_announced_ = false;

    switch (mode_) {
      case CUSTOM_SINGLE:
        FireOne(false, -1);
        break;

      case CUSTOM_FULL_AUTO:
        last_auto_shot_ = millis();
        if (!FireOne(false, -1)) trigger_held_ = false;
        break;

      case CUSTOM_CHARGE:
      case CUSTOM_OVERLOAD:
        // Fire on release after measuring the hold duration.
        break;

      case CUSTOM_RECHARGE:
        if (static_cast<int32_t>(millis() - recharge_ready_at_) >= 0) {
          if (FireOne(false, -1)) {
            recharge_ready_at_ = millis() + config_.recharge_cooldown_ms;
          }
        } else {
          SaberBase::DoEffect(EFFECT_EMPTY, 0);
        }
        break;

      case CUSTOM_BURST:
        if (FireOne(false, -1)) {
          burst_remaining_ = config_.burst_count - 1;
          burst_next_time_ = millis() + config_.burst_interval_ms;
        }
        break;
    }
  }

  void TriggerReleased() {
    trigger_held_ = false;
    const uint32_t held_ms = millis() - trigger_started_;

    if (mode_ == CUSTOM_CHARGE) {
      int level = 0;
      if (held_ms >= static_cast<uint32_t>(config_.charge_min_ms)) {
        level = (held_ms * config_.charge_levels) /
                static_cast<uint32_t>(config_.charge_max_ms);
      }
      if (level >= config_.charge_levels) level = config_.charge_levels - 1;
      if (level < 0) level = 0;
      FireOne(false, level);
    } else if (mode_ == CUSTOM_OVERLOAD) {
      if (static_cast<int32_t>(millis() - overload_ready_at_) >= 0 &&
          held_ms >= static_cast<uint32_t>(config_.overload_charge_ms)) {
        if (FireOne(true, -1)) {
          overload_ready_at_ = millis() + config_.overload_cooldown_ms;
        }
      } else {
        SaberBase::DoEffect(EFFECT_EMPTY, 0);
      }
      overload_ready_announced_ = false;
    }
  }
};

#endif  // PROPS_BLASTER_CUSTOM_COMMON_H
