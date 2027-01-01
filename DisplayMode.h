#pragma once
#include <string>

enum class DisplayMode
{
    Fullscreen = 0,
    Windowed = 1,   // 1280x720
    Small = 2       // 960x540
};

inline DisplayMode nextDisplayMode(DisplayMode mode)
{
    int next = (static_cast<int>(mode) + 1) % 3;
    return static_cast<DisplayMode>(next);
}

inline std::string displayModeLabel(DisplayMode mode)
{
    switch (mode)
    {
    case DisplayMode::Fullscreen: return "FULLSCREEN";
    case DisplayMode::Windowed:   return "WINDOWED (1280x720)";
    case DisplayMode::Small:      return "SMALL (960x540)";
    }
    return "FULLSCREEN";
}
