// Wrapper-level test: indices, params and outputs as the MetaModule firmware sees them
#include "../re_fam.hh"
#include <cstdio>

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)

int main() {
	using I = ReFamInfo;
	using H = MetaModule::CoreHelper<I>;
	ReFamModule m;
	m.set_samplerate(48000.f);

	const int p_steps = H::param_idx<I::Elem::StepsKnob>;
	const int p_park = H::param_idx<I::Elem::ParkSwitch>;
	const int i_clk = H::input_idx<I::Elem::ClockIn>;
	const int i_rst = H::input_idx<I::Elem::ResetIn>;
	const int o_adv = H::output_idx<I::Elem::AdvanceOut>;
	const int o_trg = H::output_idx<I::Elem::TriggerOut>;
	const int o_rw = H::output_idx<I::Elem::RewindGateOut>;
	const int l_first = H::light_idx<I::Elem::Step1Light>;
	CHECK(p_steps != p_park);
	CHECK(i_clk != i_rst);
	CHECK(o_adv != o_trg && o_trg != o_rw);

	m.set_param(p_steps, 3.f / 7.f); // 4 steps
	int dfam = 0, adv_prev = 0;
	auto run = [&](int n) {
		for (int i = 0; i < n; i++) {
			m.update();
			int a = m.get_output(o_adv) > 2.5f;
			if (a && !adv_prev)
				dfam = (dfam + 1) % 4;
			adv_prev = a;
		}
	};
	for (int b = 0; b < 6; b++) {
		m.set_input(i_clk, 5.f);
		run(480);
		m.set_input(i_clk, 0.f);
		run(5000);
	}
	CHECK(dfam == 2);
	CHECK(m.get_led_brightness(l_first + 2) == 1.f);
	CHECK(m.get_led_brightness(l_first + 5) == 0.f); // beyond 4 steps
	m.set_input(i_rst, 5.f);
	run(100);
	CHECK(m.get_output(o_rw) > 2.5f || dfam == 0);
	m.set_input(i_rst, 0.f);
	run(2000);
	CHECK(dfam == 0);
	CHECK(m.get_output(o_rw) == 0.f);
	CHECK(m.get_led_brightness(l_first) == 1.f);
	std::printf(failures ? "%d FAILURES\n" : "module tests passed\n", failures);
	return failures;
}
