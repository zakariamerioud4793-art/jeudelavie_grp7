// ModeSelector.cpp - Lightweight stub to avoid SFML dependency
// The inline selectMode() in the header returns Mode::Console by default
// when compiling without SFML.

#include "ModeSelector.h"
#include <iostream>

// This file is intentionally minimal to avoid requiring SFML at compile time.
// To add SFML support, define a separate launcher or add a conditional build flag.