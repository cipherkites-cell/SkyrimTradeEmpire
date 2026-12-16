#include <REL/Relocation.h>
#include <SKSE/SKSE.h>

#include <string_view>

#include "Version.h"

// The plugin's version block in the form SKSE 2.0.20 (the build for Skyrim SE 1.5.97) reads.
// add_commonlibsse_plugin() generates the newer SKSEPlugin_Query form instead, which that loader
// cannot parse and would refuse to load. Every later SKSE build still accepts this form.
//
// One DLL for every run time below; CommonLibSSE-NG multi-targeting (SE + AE) looks each game
// address up at run time through Address Library, so the mod needs "Address Library for SKSE
// Plugins" matching the running game version.
static_assert(std::string_view(ECO::kModName) == "TradeEmpire", "keep the plugin name below in step with Version.h");

SKSEPluginVersion = {
	.pluginVersion = REL::Version{
		TRADEEMPIRE_VERSION_MAJOR,
		TRADEEMPIRE_VERSION_MINOR,
		TRADEEMPIRE_VERSION_PATCH,
		0 }.pack(),
	.pluginName = "TradeEmpire",
	.author = "Eoinknd16",
	.supportEmail = "",
	// At most 15 entries: the loader walks the list up to its first empty slot.
	.compatibleVersions = {
		REL::Version{ 1, 5, 97, 0 }.pack(),   // Skyrim SE 1.5.97 (SKSE 2.0.20)
		REL::Version{ 1, 6, 353, 0 }.pack(),
		REL::Version{ 1, 6, 629, 0 }.pack(),
		REL::Version{ 1, 6, 640, 0 }.pack(),
		REL::Version{ 1, 6, 659, 0 }.pack(),
		REL::Version{ 1, 6, 682, 0 }.pack(),
		REL::Version{ 1, 6, 709, 0 }.pack(),
		REL::Version{ 1, 6, 729, 0 }.pack(),
		REL::Version{ 1, 6, 740, 0 }.pack(),
		REL::Version{ 1, 6, 790, 0 }.pack(),
		REL::Version{ 1, 6, 800, 0 }.pack(),
		REL::Version{ 1, 6, 829, 0 }.pack(),
		REL::Version{ 1, 6, 840, 0 }.pack(),
		REL::Version{ 1, 6, 850, 0 }.pack(),
		REL::Version{ 1, 6, 861, 0 }.pack(),
	},
	// Address Library in use: the loader accepts any game version that has an Address Library file,
	// including ones newer than the list above.
	.versionIndependenceEx = SKSE::PluginVersionData::kVersionIndependentEx_AddressLibraryV5,
	.versionIndependence = SKSE::PluginVersionData::kVersionIndependent_AddressLibraryPostAE,
};
