#pragma once

struct position {
    int x = 0;
    int y = 0;

    bool operator == (const position& other) const { return x == other.x && y == other.y; }
    bool operator != (const position& other) const { return !(*this == other); }
};
