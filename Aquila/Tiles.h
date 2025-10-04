/******************************************************************************/
/*!
\file		Tiles.h
\author 	Mohamed Ridhwan Bin Mohamed Afandi
\par    	email: mohamedridhwan.b@digipen.edu
\date   	TBD
\brief		Definitions for level design functions and classes. Load textures, render tiles, and add tiles to the tile map.

        - Tiles are rendered based on the camera's position and rotation.
        - Tiles can be added, removed, and modified based on user input.
        - Tiles can be saved to a file and loaded from a file.
        - Tiles can be edited in the Tile Editor.


Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
/******************************************************************************/


#pragma once

#include <AEEngine.h>
#include <vector>
#include "Camera.h"
#include "collision.h"
#include "Player.h"
#include "Bullet.h"

// Tile size
#define TILE_SIZE 200

// Tile types
enum class TileType {
    Empty,
    Grass,
    Dirt,
    Water,
    Stone,
    StoneTile,
    WoodTile,
    NumTiles
};

enum class WallType {
    Empty,
    LightWall,
    WoodWall,
    NumWalls
};

enum class WallOrientation
{
    Top,
    Bottom,
    Left,
    Right,
    NumOrientations
};


// Tile structure. Contains the position, mesh, type and texture of one tile
struct Tile {
    AEVec2 position = { 0,0 };   // Current position
    TileType type = TileType::Empty; // Type of tile
    AEGfxTexture* texture = nullptr; // Pointer to the texture
};

struct Walls {
    AEVec2 position = { 0,0 };   // Current position
    WallType type = WallType::Empty; // Type of wall
    WallOrientation orientation = WallOrientation::Top; // Orientation of the wall
    AEGfxTexture* texture = nullptr; // Pointer to the texture
    AABB aabb = {}; // AABB for the wall
};



// TileMap class. Contains a list of tiles and methods to manipulate them
class TileMap {
public:
    // Deleted copy constructor and assignment operator
    TileMap(const TileMap&) = delete;
    TileMap& operator=(const TileMap&) = delete;
    // Destructor
    void LoadTextures();
    // Render the tilemap
    void Render();
    // Add a tile to the tilemap
    Tile& AddTile();
    // Remove a tile from the tilemap
    void RemoveTile(int index);
    // Initialize a single tile
    void InitializeTile(Tile& tile) const;
    // Initialize the tilemap
    void InitializeTiles();
    // Get a tile from the tilemap
    Tile& GetTile(int index) { return tiles[index]; }
    // Unload the tilemap
    void Unload();
    // Initialize a basic square map of stone tiles
    //void InitializeSquareMap(AEVec2 startingPosition, int startTile, int endTile);
    // Tile editor function to add, remove and modify tiles. Implemented in update function of game state
    void Tile_Editor();
    // Load a tilemap from a file
    void LoadFromFile(const char* filename);
    // Get the tile index based on the x and y position. Implemented in TileEditor only
    int GetTileIndex(float x, float y);
    // Get the wall index based on the x and y position and orientation selected. Implemented in TileEditor only
    int GetWallIndex(float x, float y, WallOrientation orientation);
    // Load walls
    //void LoadWalls();
    // Add a wall to the tilemap
    Walls& AddWall();
    // Remove a wall from the tilemap
    void RemoveWall(int index);
    void RemoveWall(Walls& wall);
    // Get a wall from the tilemap
    Walls& GetWall(int index) { return walls[index]; };
    // Initialize a single wall
    void InitializeWall(Walls& wall);
    // Initialise walls
    void InitializeWalls();
    // Check for collision with walls
    bool CheckWallCollision(Player& gameobj);
    bool CheckWallCollisionX(Player& gameobj);
    bool CheckWallCollisionY(Player& gameobj);
    static TileMap& GetInstance() {
        static TileMap instance;
        return instance;
    }
private:
    TileMap();
    int tileCount;
    int wallCount;
    std::vector<Tile> tiles;
    std::vector<Walls> walls;
    float globalMinX, globalMaxX, globalMinY, globalMaxY;
};

