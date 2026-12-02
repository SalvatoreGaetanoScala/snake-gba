#pragma once
#include "hal/gba.hpp"

enum class Dir : u8 { Right = 0, Up = 1, Left = 2, Down = 3 };

constexpr Dir opposite(Dir d) { return Dir((u8(d) + 2) & 3); }
constexpr int dirX(Dir d) { return d == Dir::Right ? 1 : (d == Dir::Left ? -1 : 0); }
constexpr int dirY(Dir d) { return d == Dir::Down ? 1 : (d == Dir::Up ? -1 : 0); }
