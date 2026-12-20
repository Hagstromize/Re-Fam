#include "../re_fam_engine.hh"
#include <cstdio>
#include <cstdlib>

static int failures = 0;
#define CHECK(c)                                                                                                       \
	do {                                                                                                               \
		if (!(c)) {                                                                                                    \
			std::printf("FAIL line %d: %s\n", __LINE__, #c);                                                           \
			failures++;                                                                                                \
		}                                                                                                              \
	} while (0)

// Simulated DFAM: counts rising edges on Advance
struct Rig {
	ReFam::Engine e;
	int dfam_step = 0; // 0 == step 1
	bool adv_prev = false;
	int triggers = 0;
	bool trig_prev = false;
	long t = 0;
	float clock = 0, reset = 0;

	Rig() { e.set_samplerate(48000.f); }

	void run(int samples) {
		for (int i = 0; i < samples; i++, t++) {
			e.tick(clock, reset);
			bool a = e.advance_out() > 2.5f;
			if (a && !adv_prev)
				dfam_step = (dfam_step + 1) % 8; // a real DFAM always has 8 steps
			adv_prev = a;
			bool tr = e.trigger_out() > 2.5f;
			if (tr && !trig_prev)
				triggers++;
			trig_prev = tr;
		}
	}
	void pulse_clock() {
		clock = 5;
		run(480);
		clock = 0;
		run(23520); // 0.5 s per beat at 48k -> 120 bpm
	}
	void pulse_reset() {
		reset = 5;
		run(240);
		reset = 0;
		run(2400);
	}
};

int main() {
	// 1. Counting follows the DFAM, any position, any step count
	for (int steps = 1; steps <= 8; steps++) {
		for (int beats = 0; beats < 20; beats++) {
			Rig r;
			r.e.set_steps(steps);
			for (int i = 0; i < beats; i++)
				r.pulse_clock();
			CHECK(r.dfam_step == beats % steps); // the loop wraps at `steps`
			CHECK(r.dfam_step == r.e.position());
			r.pulse_reset();
			CHECK(r.dfam_step == 0);
			CHECK(r.e.position() == 0);
			CHECK(!r.e.rewinding());
		}
	}

	// 2. Reset while already on step 1 does nothing
	{
		Rig r;
		r.e.set_steps(8);
		for (int i = 0; i < 8; i++)
			r.pulse_clock();
		int before = r.dfam_step;
		r.pulse_reset();
		CHECK(before == 0 && r.dfam_step == 0);
		CHECK(!r.e.rewinding());
	}

	// 3. Park-before-first: next clock lands on step 1
	{
		Rig r;
		r.e.set_steps(8);
		r.e.set_park_before_first(true);
		r.e.sync(); // dfam physically at last step
		r.dfam_step = 7;
		for (int i = 0; i < 3; i++)
			r.pulse_clock();
		r.pulse_reset();
		CHECK(r.dfam_step == 7);
		r.pulse_clock();
		CHECK(r.dfam_step == 0);
	}

	// 4. Clock during rewind is delayed, not lost
	{
		Rig r;
		r.e.set_steps(8);
		for (int i = 0; i < 5; i++)
			r.pulse_clock();
		int trig_before = r.triggers;
		r.reset = 5;
		r.run(10);
		r.reset = 0;
		r.clock = 5; // clock arrives mid-rewind
		r.run(100);
		r.clock = 0;
		r.run(5000);
		CHECK(r.triggers == trig_before + 1);
		CHECK(r.dfam_step == 1); // rewound to 0, then the delayed clock advanced once
		CHECK(r.dfam_step == r.e.position());
	}

	// 5. Reset coincident with clock: clock swallowed, result is step 1
	{
		Rig r;
		r.e.set_steps(8);
		for (int i = 0; i < 3; i++)
			r.pulse_clock();
		r.clock = 5;
		r.reset = 5;
		r.run(300);
		r.clock = 0;
		r.reset = 0;
		r.run(5000);
		CHECK(r.dfam_step == 0);
	}

	// 6. Rewind finishes within ~7 pulses * period, rewind gate is released
	{
		Rig r;
		r.e.set_steps(8);
		r.e.set_rewind_period_ms(2.f);
		for (int i = 0; i < 1; i++)
			r.pulse_clock(); // pos 1 -> needs 7 pulses
		r.reset = 5;
		r.run(240);
		r.reset = 0;
		r.run((int)(0.020f * 48000)); // 20 ms
		CHECK(r.dfam_step == 0);
		CHECK(!r.e.rewinding());
	}

	// 7. Sync aligns the counter
	{
		Rig r;
		r.e.set_steps(4);
		r.dfam_step = 2; // unknown to engine
		r.pulse_reset();
		CHECK(r.dfam_step == 2); // engine believes pos=0, does nothing: why a Sync is needed
		r.dfam_step = 0;
		r.e.sync();
		r.pulse_clock();
		r.pulse_clock();
		r.pulse_reset();
		CHECK(r.dfam_step == 0);
	}

	// 8. No clock through while rewinding on trigger output; adv width sane at other sample rates
	{
		Rig r;
		r.e.set_samplerate(96000.f);
		r.e.set_steps(8);
		for (int i = 0; i < 4; i++) {
			r.clock = 5;
			r.run(960);
			r.clock = 0;
			r.run(47040);
		}
		r.reset = 5;
		r.run(480);
		r.reset = 0;
		r.run(9600);
		CHECK(r.dfam_step == 0);
	}

	// 9. Park-before-first with a short loop: next clock after Reset is step 1
	{
		Rig r;
		r.e.set_steps(4);
		r.e.set_park_before_first(true);
		r.e.sync();
		r.dfam_step = 7;
		for (int i = 0; i < 3; i++)
			r.pulse_clock();
		CHECK(r.dfam_step == 2);
		r.pulse_reset();
		CHECK(r.dfam_step == 7);
		r.pulse_clock();
		CHECK(r.dfam_step == 0);
	}

	std::printf(failures ? "%d FAILURES\n" : "all tests passed\n", failures);
	return failures ? 1 : 0;
}
