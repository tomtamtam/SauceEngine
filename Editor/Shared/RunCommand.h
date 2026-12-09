#pragma once

#include <cstdlib>
#include <filesystem>
#include <string>

inline void RunCommand(const std::string &cmnd, const std::string &wd)
{
    auto oldWd = std::filesystem::current_path();
    std::filesystem::current_path(wd);
    std::system(cmnd.c_str());
    std::filesystem::current_path(oldWd);
}
