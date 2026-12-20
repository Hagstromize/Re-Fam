#pragma once
// Re-Fam engine: tracks the DFAM sequencer position and rewinds it to step 1 on
// Reset by sending fast Advance pulses. The DFAM always has 8 steps: a shorter
// loop is made by skipping the remaining steps with the same fast pulses.
// No SDK dependencies, so it can be unit-tested natively.

#include <algorithm>
#include <cmath>

namespace ReFam
{

class Engine {
public:
	static constexpr float HighVolts = 5.f;
	static constexpr int MaxSteps = 8; // the DFAM sequencer length

	void set_samplerate(float sr) {
		sr_ = sr > 1000.f ? sr : 48000.f;
		update_timings();
	}

	// 1..8: loop length. The DFAM itself keeps running over 8 steps
	void set_steps(int n) {
		steps_ = std::clamp(n, 1, MaxSteps);
	}

	// false: rewind until the DFAM sits ON step 1
	// true:  rewind until the DFAM sits on step 8, so that the next clock
	//        advance lands on step 1 (use if your first beat after Reset plays step 2)
	void set_park_before_first(bool b) {
		park_before_ = b;
	}

	// Time between two fast rewind pulses in milliseconds (1..10)
	void set_rewind_period_ms(float ms) {
		rewind_period_ms_ = std::clamp(ms, 1.f, 10.f);
		update_timings();
	}

	// "The DFAM is on its park position right now": re-aligns the counter
	void sync() {
		pos_ = target();
		pending_clock_ = false;
		rewinding_ = false;
	}

	// Call once per audio sample
	void tick(float clock_v, float reset_v) {
		const bool clk_edge = schmitt(clock_v, clk_high_);
		const bool rst_edge = schmitt(reset_v, rst_high_);

		if (adv_timer_ > 0)
			adv_timer_--;
		if (trig_timer_ > 0)
			trig_timer_--;
		if (gap_timer_ > 0 && adv_timer_ == 0)
			gap_timer_--;

		if (clk_edge)
			pending_clock_ = true;

		if (rst_edge && !(rewinding_ && goal_ == target()) && pos_ != target()) {
			rewinding_ = true;
			goal_ = target();
			pending_clock_ = false; // a clock arriving together with Reset is swallowed
		}

		const bool bus_free = adv_timer_ == 0 && gap_timer_ == 0;

		if (rewinding_) {
			if (bus_free) {
				if (pos_ == goal_) {
					rewinding_ = false; // pulse + gap of the last rewind step are done
				} else {
					fire_advance(fast_high_samples_, fast_gap_samples_);
				}
			}
		}

		if (!rewinding_ && pending_clock_ && bus_free) {
			// loop end: go to step 8 first, so that this clock lands on step 1
			if (pos_ >= steps_ - 1 && pos_ < MaxSteps - 1) {
				rewinding_ = true;
				goal_ = MaxSteps - 1;
			} else {
				pending_clock_ = false;
				fire_advance(clock_pulse_samples_, min_gap_samples_);
				trig_timer_ = trig_pulse_samples_;
			}
		}
	}

	float advance_out() const {
		return adv_timer_ > 0 ? HighVolts : 0.f;
	}
	float trigger_out() const {
		return trig_timer_ > 0 ? HighVolts : 0.f;
	}
	float rewind_gate_out() const {
		return rewinding_ ? HighVolts : 0.f;
	}

	bool rewinding() const {
		return rewinding_;
	}
	int position() const { // 0 = step 1
		return pos_;
	}
	int steps() const {
		return steps_;
	}

private:
	int target() const {
		return park_before_ ? MaxSteps - 1 : 0;
	}

	void fire_advance(int high_samples, int gap_samples) {
		adv_timer_ = std::max(high_samples, 1);
		gap_timer_ = gap_samples;
		pos_ = (pos_ + 1) % MaxSteps;
	}

	static bool schmitt(float v, bool &state) {
		bool edge = false;
		if (!state && v > 2.0f) {
			state = true;
			edge = true;
		} else if (state && v < 0.8f) {
			state = false;
		}
		return edge;
	}

	void update_timings() {
		const float per_ms = sr_ / 1000.f;
		fast_high_samples_ = std::max(1, (int)std::lround(rewind_period_ms_ * 0.5f * per_ms));
		fast_gap_samples_ = std::max(1, (int)std::lround(rewind_period_ms_ * 0.5f * per_ms));
		clock_pulse_samples_ = std::max(1, (int)std::lround(2.f * per_ms));
		trig_pulse_samples_ = std::max(1, (int)std::lround(5.f * per_ms));
		min_gap_samples_ = std::max(1, (int)std::lround(1.f * per_ms));
	}

	float sr_ = 48000.f;
	float rewind_period_ms_ = 2.f;
	int steps_ = 8;
	bool park_before_ = false;

	int pos_ = 0;
	int goal_ = 0;
	bool rewinding_ = false;
	bool pending_clock_ = false;
	bool clk_high_ = false;
	bool rst_high_ = false;

	int adv_timer_ = 0;
	int gap_timer_ = 0;
	int trig_timer_ = 0;

	int fast_high_samples_ = 48;
	int fast_gap_samples_ = 48;
	int clock_pulse_samples_ = 96;
	int trig_pulse_samples_ = 240;
	int min_gap_samples_ = 48;
};

} // namespace ReFam
