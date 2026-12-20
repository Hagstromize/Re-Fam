#pragma once
#include "CoreModules/elements/element_info.hh"
#include <array>

namespace ReFamHelpers
{
using namespace MetaModule;

constexpr Element jack_in(float x, float y, const char *name) {
	JackInput e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = name;
	e.image = "ReFam/components/jack.png";
	return e;
}

constexpr Element jack_out(float x, float y, const char *name) {
	JackOutput e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = name;
	e.image = "ReFam/components/jack.png";
	return e;
}

constexpr Element led(float x, float y, const char *name, RGB565 color) {
	MonoLight e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = name;
	e.image = "ReFam/components/led.png";
	e.color = color;
	return e;
}

constexpr Element steps_knob(float x, float y) {
	KnobSnapped e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = "Steps";
	e.image = "ReFam/components/knob.png";
	e.num_pos = 8;
	e.pos_names = {"1", "2", "3", "4", "5", "6", "7", "8"};
	e.default_value = 1.f; // 8 steps
	return e;
}

constexpr Element rate_knob(float x, float y) {
	Knob e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = "Rewind";
	e.image = "ReFam/components/knob.png";
	e.default_value = 0.11f; // about 2 ms
	e.display_base = 1.f;
	e.display_mult = 9.f;
	e.units = "ms";
	e.display_precision = 1;
	return e;
}

constexpr Element park_switch(float x, float y) {
	FlipSwitch e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = "Park";
	e.image = "ReFam/components/switch_up.png";
	e.num_pos = 2;
	e.frames = {"ReFam/components/switch_up.png", "ReFam/components/switch_down.png"};
	e.pos_names = {"On 1", "Before 1"};
	e.default_value = 0;
	return e;
}

constexpr Element sync_button(float x, float y) {
	MomentaryButton e{};
	e.x_mm = x;
	e.y_mm = y;
	e.coords = Coords::Center;
	e.short_name = "Sync";
	e.image = "ReFam/components/button.png";
	e.pressed_image = "ReFam/components/button_pressed.png";
	return e;
}

} // namespace ReFamHelpers

struct ReFamInfo : MetaModule::ModuleInfoBase {
	static constexpr std::string_view slug{"ReFam"};
	static constexpr std::string_view description{"Reset helper for the Moog DFAM"};
	static constexpr uint32_t width_hp = 8;
	static constexpr std::string_view png_filename{"ReFam/refam_panel.png"};

	using enum MetaModule::Coords;

	static constexpr std::array<MetaModule::Element, 18> Elements{{
		ReFamHelpers::steps_knob(11.f, 27.f),                                                 // StepsKnob
		ReFamHelpers::rate_knob(29.6f, 27.f),                                                 // RewindKnob
		ReFamHelpers::park_switch(11.f, 45.f),                                                // ParkSwitch
		ReFamHelpers::sync_button(29.6f, 45.f),                                               // SyncButton
		ReFamHelpers::led(8.f, 58.f, "Step 1", Colors565::Green),                             // Step1 .. Step8
		ReFamHelpers::led(16.f, 58.f, "Step 2", Colors565::Green),
		ReFamHelpers::led(24.f, 58.f, "Step 3", Colors565::Green),
		ReFamHelpers::led(32.f, 58.f, "Step 4", Colors565::Green),
		ReFamHelpers::led(8.f, 66.f, "Step 5", Colors565::Green),
		ReFamHelpers::led(16.f, 66.f, "Step 6", Colors565::Green),
		ReFamHelpers::led(24.f, 66.f, "Step 7", Colors565::Green),
		ReFamHelpers::led(32.f, 66.f, "Step 8", Colors565::Green),
		ReFamHelpers::led(20.3f, 76.f, "Rewind LED", Colors565::Red),                         // RewindLight
		ReFamHelpers::jack_in(11.f, 89.f, "Clock In"),                                        // ClockIn
		ReFamHelpers::jack_in(29.6f, 89.f, "Reset In"),                                       // ResetIn
		ReFamHelpers::jack_out(11.f, 103.f, "Advance Out"),                                   // AdvanceOut
		ReFamHelpers::jack_out(29.6f, 103.f, "Trigger Out"),                                  // TriggerOut
		ReFamHelpers::jack_out(20.3f, 117.f, "Rewind Gate Out"),                              // RewindGateOut
	}};

	enum class Elem {
		StepsKnob,
		RewindKnob,
		ParkSwitch,
		SyncButton,
		Step1Light,
		Step2Light,
		Step3Light,
		Step4Light,
		Step5Light,
		Step6Light,
		Step7Light,
		Step8Light,
		RewindLight,
		ClockIn,
		ResetIn,
		AdvanceOut,
		TriggerOut,
		RewindGateOut,
	};
};
