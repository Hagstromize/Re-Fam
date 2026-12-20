#include "CoreModules/register_module.hh"
#include "re_fam.hh"

extern "C" void init() {
	MetaModule::register_module<ReFamModule, ReFamInfo>("ReFam");
}
