#pragma once

#include <string>

#include "Editor/UI/Core/Console.h"

struct ViewStates
{
	bool runWindow = true, fps = false, hierarchy = true, inspector = true, console = true, browser = true, viewport = true;
};

class Settings
{
public:
	void Serialize();
	void Deserialize();

	void SetConsole(Console *console);

	std::string editorCmnd { "$TERM -e"};
	ViewStates viewStates;
private:
	Console *m_Console;
};
