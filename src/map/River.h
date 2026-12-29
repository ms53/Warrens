#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cstdint>

class River {
public:
    using TileCoord = sf::Vector2i;

    uint16_t id = 0;
    std::string name;
    std::vector<TileCoord> route;
    float discharge = 1.f;

    River(uint32_t riverID, TileCoord source);
    void addTile(TileCoord coord); // <-- Accepts a single sf::Vector2i
    TileCoord getSource() const;
    TileCoord getMouth() const;
    bool containsTile(int x, int y) const;
};