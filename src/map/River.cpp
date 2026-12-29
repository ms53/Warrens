#include "River.h"
#include <SFML/Graphics.hpp>
#include "River.h"
#include <vector>
#include <string>
#include <cstdint>
using namespace std;

River::River(uint32_t riverID, TileCoord source)
    : id(static_cast<uint16_t>(riverID))
{
    route.push_back(source);
}

void River::addTile(TileCoord coord) {
    if (route.empty() || route.back() != coord)
        route.push_back(coord);
}

River::TileCoord River::getSource() const {
    return route.front();
}

River::TileCoord River::getMouth() const {
    return route.back();
}

bool River::containsTile(int x, int y) const {
    for (const auto& coord : route) {
        if (coord.x == x && coord.y == y)
            return true;
    }
    return false;
}

