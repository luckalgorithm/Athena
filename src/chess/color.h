#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include "constants.h"

namespace athena
{

class Color;

class Team
{
    public: enum : uint8_t
    {
        RY = 0,
        BG = 1,
    };

    public:
    constexpr Team() = default;
    constexpr Team(uint8_t value) noexcept : value_(value) {}

    explicit constexpr operator uint8_t() const noexcept { return value_; }

    constexpr Team enemy() const noexcept { return Team(value_ ^ 1); }
    constexpr Color rb() const noexcept;
    constexpr Color yg() const noexcept;

    uint8_t value_;
};

class Color
{
    public: enum : uint8_t
    {
        Red    = 0,
        Blue   = 1,
        Yellow = 2,
        Green  = 3,
        RY     = 4,
        BG     = 5,
        RBYG   = 6,
        None   = 7,
    };

    public:
    constexpr Color() = default;
    constexpr Color(uint8_t value) noexcept : value_(value) {}
    Color(std::string_view color) noexcept;

    explicit constexpr operator uint8_t() const noexcept { return value_; }

    constexpr Color next() const noexcept { return Color((value_ + 1) & 0b011); }
    constexpr Color ally() const noexcept { return Color((value_ + 2) & 0b011); }
    constexpr Color prev() const noexcept { return Color((value_ + 3) & 0b011); }

    constexpr Team team() const noexcept { return Team(value_ & 0b1); }
    constexpr Team enemy() const noexcept { return Team((value_ & 0b1) ^ 0b1); }

    std::string uci() const noexcept;

    constexpr bool is_teammate(Color color) noexcept {
        return ((value_ ^ color.value_) & 0b1) == 0;
    }

    constexpr bool is_opponent(Color color) noexcept {
        return ((value_ ^ color.value_) & 0b1) == 1;
    }

    uint8_t value_;
};

constexpr Color Team::rb() const noexcept { return Color(value_); }
constexpr Color Team::yg() const noexcept { return Color(value_ | 0b10); }

inline constexpr bool operator==(Team lhs, Team rhs) noexcept {
    return static_cast<uint8_t>(lhs) == static_cast<uint8_t>(rhs);
}

inline constexpr bool operator!=(Team lhs, Team rhs) noexcept {
    return static_cast<uint8_t>(lhs) != static_cast<uint8_t>(rhs);
}

inline constexpr bool operator==(Color lhs, Color rhs) noexcept {
    return static_cast<uint8_t>(lhs) == static_cast<uint8_t>(rhs);
}

inline constexpr bool operator!=(Color lhs, Color rhs) noexcept {
    return static_cast<uint8_t>(lhs) != static_cast<uint8_t>(rhs);
}

inline constexpr std::array<std::array<Color, GUIDES_SIZE>, COLOR_NB> GUILDS =
{{
    {Color::Red, Color::Yellow},
    {Color::Blue, Color::Green},
    {Color::Yellow, Color::Red},
    {Color::Green, Color::Blue},
}};

inline constexpr std::array<Color, GUIDES_SIZE> opponents(Color color) noexcept {
    return GUILDS[static_cast<uint8_t>(color.next())];
}

inline constexpr std::array<Color, GUIDES_SIZE> teammates(Color color) noexcept {
    return GUILDS[static_cast<uint8_t>(color)];
}

consteval std::array<Team, TEAM_NB> team_array()
{
    return {Team::RY, Team::BG};
}

inline constexpr std::array<Color, COLOR_NB> COLOR_ARRAY =
{
    Color::Red,
    Color::Blue,
    Color::Yellow,
    Color::Green,
};

inline constexpr std::array<Color, COLOR_NB> color_array() noexcept {
    return COLOR_ARRAY;
}

} // namespace athena
