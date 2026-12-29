#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cmath>
#include <algorithm>
#include "MapSize.h"
#include "WorldType.h"
#include "Tile.h"
#include "River.h"
#include "Perlin.h"
class Map
{
private:
	std::vector<Tile> tiles;
	std::vector<River> rivers;
	int width = 0;
	int height = 0;
	float mapWorldWidth = 0.f;
	float mapWorldHeight = 0.f;
	void computeWorldSize()
	{
		mapWorldWidth = width * TileMetrics::Width;
		mapWorldHeight = height * TileMetrics::Height * 0.75f;
	}
	float wrapOffsetX = 0.f;
	MapSize mapSize;

	float macroInlandSea(const sf::Vector2f& p, Perlin& n) const;

	float continentalFractal(const sf::Vector2f& p, Perlin& noise) const;
	float archipelagoFractal(const sf::Vector2f& p,Perlin& noise) const;
	float fractalFractal(const sf::Vector2f& p, Perlin& noise)const;
	sf::Vector2f warpPosition(const sf::Vector2f& pos, Perlin& noise) const;
	bool isLand(const Tile& tile);

	void generateRivers();
	void drawRivers(sf::RenderWindow& window, const sf::RenderStates& states);

public:
	Map(MapSize size, WorldType type);
	void draw(sf::RenderWindow& window);
	void generateTerrain(WorldType type);
	const std::vector<River>& getRivers() const {
		return rivers;
	};
	std::vector<std::vector<Tile*>> findLandmasses();

	int getWidth() const { return width; }
	int getHeight() const { return height; }
	float getMapWorldWidth() const { return mapWorldWidth; }
	float getMapWorldHeight() const { return mapWorldHeight; }
	MapSize getMapSize() const { return mapSize; }
	Tile* getTile(int x, int y);
	Tile* getTileAtPosition(const sf::Vector2f& pos);
	void getNeighbors(int x, int y, std::vector<Tile*>& out);

	struct CubeCoord {
		int x, y, z;
	};

	struct CubeCoordF {
		float x, y, z;
	};
	
	CubeCoord offsetToCube(int x, int y) const;
	std::pair<int, int> cubeToOffset(const CubeCoord& c) const;
	CubeCoordF worldToCube(const sf::Vector2f& pos) const;
	CubeCoord cubeRound(const CubeCoordF& cube) const;

	void updateWrapping(float cameraX);
	void shiftLeft();
	void shiftRight();
};