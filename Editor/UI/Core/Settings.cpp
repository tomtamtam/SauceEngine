#include <cstdlib>

#include <filesystem>
#include <format>
#include <fstream>
#include <stdexcept>

#include "Settings.h"

#include "Editor/UI/Core/Console.h"

#include "json/include/single_include/nlohmann/json.hpp"

using json = nlohmann::json;

namespace fs = std::filesystem;

constexpr const char *CONFIG_PATH_ORIGIN { "/usr/share/SauceEngine/config.json" };

static fs::path GetConfigDir()
{
	if(const char *xdg = std::getenv("XDG_CONFIG_HOME"); xdg && *xdg)
		return fs::path(xdg) / "sauce-editor";

	if(const char *home = std::getenv("HOME"); home && *home)
		return fs::path(home) / ".config" / "sauce-editor";

	throw std::runtime_error("Neither XDG_CONFIG_HOME nor HOME is set");
}

static fs::path GetConfigPath()
{
	return GetConfigDir() / "config.json";
}

void CreateConfig()
{
	const fs::path dir = GetConfigDir();
	const fs::path path = GetConfigPath();

	fs::create_directories(dir);

	if(!fs::exists(path))
		fs::copy_file(CONFIG_PATH_ORIGIN, path);
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ViewStates,
	runWindow, fps, hierarchy, inspector, console, browser, viewport)

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Settings,
	editorCmnd, viewStates)

void Settings::Serialize()
{
	m_Console->Put(MessageType::INFO, std::format("Serializing Config '{} {} &'", editorCmnd, GetConfigPath()));
	CreateConfig();

	json j;
	j["editorCmnd"] = editorCmnd;

	std::ofstream f(GetConfigPath());
	f << json(*this).dump(4);
}

void Settings::Deserialize()
{
	m_Console->Put(MessageType::INFO, std::format("Deserializing Config '{} {} &'", editorCmnd, GetConfigPath()));
	CreateConfig();

	std::ifstream f(GetConfigPath());
	json j = json::parse(f, nullptr, false);

	if(j.empty())
	{
		Serialize();
		return;
	}

	j.get_to(*this);
}

void Settings::SetConsole(Console *console)
{
	m_Console = console;
}
