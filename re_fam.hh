#pragma once
#include "CoreModules/CoreHelper.hh"
#include "CoreModules/CoreProcessor.hh"
#include "re_fam_engine.hh"
#include "re_fam_info.hh"
#include <cmath>

class ReFamModule : public CoreProcessor, MetaModule::CoreHelper<ReFamInfo> {
	using enum ReFamInfo::Elem;

public:
	void update() override {
		engine.tick(clock_in, reset_in);
	}

	void set_samplerate(float sr) override {
		engine.set_samplerate(sr);
	}

	void set_param(int param_id, float val) override {
		if (param_id == param_idx<StepsKnob>) {
			steps_knob = val;
			engine.set_steps(1 + (int)std::lround(std::clamp(val, 0.f, 1.f) * 7.f));
		} else if (param_id == param_idx<RewindKnob>) {
			rewind_knob = val;
			engine.set_rewind_period_ms(1.f + 9.f * val);
		} else if (param_id == param_idx<ParkSwitch>) {
			park_switch = val;
			engine.set_park_before_first(val > 0.5f);
		} else if (param_id == param_idx<SyncButton>) {
			bool pressed = val > 0.5f;
			if (pressed && !sync_pressed)
				engine.sync();
			sync_pressed = pressed;
		}
	}

	float get_param(int param_id) const override {
		if (param_id == param_idx<StepsKnob>)
			return steps_knob;
		if (param_id == param_idx<RewindKnob>)
			return rewind_knob;
		if (param_id == param_idx<ParkSwitch>)
			return park_switch;
		if (param_id == param_idx<SyncButton>)
			return sync_pressed ? 1.f : 0.f;
		return 0.f;
	}

	void set_input(int input_id, float val) override {
		if (input_id == input_idx<ClockIn>)
			clock_in = val;
		else if (input_id == input_idx<ResetIn>)
			reset_in = val;
	}

	float get_output(int output_id) const override {
		if (output_id == output_idx<AdvanceOut>)
			return engine.advance_out();
		if (output_id == output_idx<TriggerOut>)
			return engine.trigger_out();
		if (output_id == output_idx<RewindGateOut>)
			return engine.rewind_gate_out();
		return 0.f;
	}

	float get_led_brightness(int led_id) const override {
		constexpr int first = light_idx<Step1Light>;
		if (led_id >= first && led_id < first + ReFam::Engine::MaxSteps) {
			int step = led_id - first;
			if (step >= engine.steps())
				return 0.f;
			return step == engine.position() ? 1.f : 0.12f;
		}
		if (led_id == light_idx<RewindLight>)
			return engine.rewinding() ? 1.f : 0.f;
		return 0.f;
	}

private:
	ReFam::Engine engine;
	float clock_in = 0.f;
	float reset_in = 0.f;
	float steps_knob = 1.f;
	float rewind_knob = 0.11f;
	float park_switch = 0.f;
	bool sync_pressed = false;
};
