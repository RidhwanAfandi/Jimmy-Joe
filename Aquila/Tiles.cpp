/******************************************************************************/
/*!
\file		Tiles.cpp
\author 	Mohamed Ridhwan Bin Mohamed Afandi
\par    	email: mohamedridhwan.b@digipen.edu
\date   	TBD
\brief		TBD

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited.
 */
 /******************************************************************************/


// Tiles.cpp
#include <AEEngine.h>
#include <cstdlib>
#include <string>
#include "Tiles.h"
#include "LoadingManager.h"

// Used For Tile Editor
int selectedTileType = 0;
int selectedWallType = 0;
int selectedWallOrientation = 0;
bool wallEditor = false;

// Shared textures for all tiles
AEGfxTexture* grass = nullptr;
AEGfxTexture* dirt = nullptr;
AEGfxTexture* water = nullptr;
AEGfxTexture* stone = nullptr;
AEGfxTexture* stonetile = nullptr;
AEGfxTexture* woodtile = nullptr;
AEGfxTexture* lightwalltop = nullptr;
AEGfxTexture* lightwallbottom = nullptr;
AEGfxTexture* lightwallleft = nullptr;
AEGfxTexture* lightwallright = nullptr;
AEGfxTexture* woodwalltop = nullptr;
AEGfxTexture* woodwallbottom = nullptr;
AEGfxTexture* woodwallleft = nullptr;
AEGfxTexture* woodwallright = nullptr;

AEGfxVertexList* tileMesh = nullptr;

// TileMap constructor
TileMap::TileMap()
    : tileCount(0), wallCount(0), globalMinX(0), globalMaxX(0), globalMinY(0), globalMaxY(0)
{
}

// Function to load shared textures
void TileMap::LoadTextures()
{
    if (!grass) grass = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_01.png");
    if (!dirt) dirt = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_05.png");
    if (!water) water = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_20.png");
    if (!stone) stone = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_07.png");
    if (!stonetile) stonetile = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_11.png");
    if (!woodtile) woodtile = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_96.png");
    if (!lightwalltop) lightwalltop = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_518.png");
    if (!lightwallbottom) lightwallbottom = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_519.png");
    if (!lightwallleft) lightwallleft = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_491.png");
    if (!lightwallright) lightwallright = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_492.png");
    if (!woodwalltop) woodwalltop = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_466.png");
    if (!woodwallbottom) woodwallbottom = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_467.png");
    if (!woodwallleft) woodwallleft = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_439.png");
    if (!woodwallright) woodwallright = AEGfxTextureLoad("Assets/kenney_top-down-shooter/PNG/Tiles/tile_440.png");
}

// Render function for the tile map
void TileMap::Render()
{
    Camera& camera = Camera::GetInstance();
    float camX, camY, camRotation;
    camera.GetPosition(camX, camY);
    camRotation = camera.GetRotation();

    float winMinX = AEGfxGetWinMinX() / camera.GetZoom() + camX;
    float winMinY = AEGfxGetWinMinY() / camera.GetZoom() + camY;
    float winMaxX = AEGfxGetWinMaxX() / camera.GetZoom() + camX;
    float winMaxY = AEGfxGetWinMaxY() / camera.GetZoom() + camY;

    float cosRot = static_cast<float>(fabs(cos(camRotation)));
    float sinRot = static_cast<float>(fabs(sin(camRotation)));

    float halfWinWidth = (winMaxX - winMinX) / 2;
    float halfWinHeight = (winMaxY - winMinY) / 2;

    winMinX -= halfWinWidth * cosRot + halfWinHeight * sinRot;
    winMinY -= halfWinWidth * sinRot + halfWinHeight * cosRot;
    winMaxX += halfWinWidth * cosRot + halfWinHeight * sinRot;
    winMaxY += halfWinWidth * sinRot + halfWinHeight * cosRot;

    for (auto& tile : tiles)
    {
        if (tile.position.x + TILE_SIZE < winMinX ||
            tile.position.x - TILE_SIZE > winMaxX ||
            tile.position.y + TILE_SIZE < winMinY ||
            tile.position.y - TILE_SIZE > winMaxY)
        {
            continue;
        }

        AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
        AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
        AEGfxSetBlendMode(AE_GFX_BM_BLEND);
        AEGfxSetTransparency(1.0f);
        AEGfxTextureSet(tile.texture, 0, 0);

        AEMtx33 trans, scale, rotCam, finalTransform;
        AEMtx33Scale(&scale, TILE_SIZE * camera.GetZoom(), TILE_SIZE * camera.GetZoom());
        AEMtx33Rot(&rotCam, -camRotation);
        AEMtx33Trans(&trans, (tile.position.x - camX) * camera.GetZoom(), (tile.position.y - camY) * camera.GetZoom());

        AEMtx33Concat(&finalTransform, &rotCam, &trans);
        AEMtx33Concat(&finalTransform, &finalTransform, &scale);

        AEGfxSetTransform(finalTransform.m);
        AEGfxMeshDraw(tileMesh, AE_GFX_MDM_TRIANGLES);
    }
    for (Walls& wall : walls)
    {
        if (wall.position.x + TILE_SIZE < winMinX ||
            wall.position.x - TILE_SIZE > winMaxX ||
            wall.position.y + TILE_SIZE < winMinY ||
            wall.position.y - TILE_SIZE > winMaxY)
        {
            continue;
        }

        AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
        AEGfxSetColorToMultiply(1.0f, 1.0f, 1.0f, 1.0f);
        AEGfxSetBlendMode(AE_GFX_BM_BLEND);
        AEGfxSetTransparency(1.f);
        AEGfxTextureSet(wall.texture, 0.f, 0.f);


        AEMtx33 trans, scale, rotCam, finalTransform;
        AEMtx33Scale(&scale, TILE_SIZE * camera.GetZoom(), TILE_SIZE * camera.GetZoom());
        AEMtx33Rot(&rotCam, -camRotation);
        AEMtx33Trans(&trans, (wall.position.x - camX) * camera.GetZoom(), (wall.position.y - camY) * camera.GetZoom());

        AEMtx33Concat(&finalTransform, &rotCam, &trans);
        AEMtx33Concat(&finalTransform, &finalTransform, &scale);

        AEGfxSetTransform(finalTransform.m);
        AEGfxMeshDraw(tileMesh, AE_GFX_MDM_TRIANGLES);
    }
}

// Function to add tiles to the tile map
Tile& TileMap::AddTile()
{
    tiles.emplace_back();
    ++tileCount;
    return tiles.back();
}

void TileMap::RemoveTile(int index)
{
    if (index < 0 || index > tileCount - 1) {
        // Index out of range
        return;
    }
    // Unassign texture
    tiles[index].texture = nullptr;
    // Remove the tile from the vector
    tiles.erase(tiles.begin() + index);
    // Decrement
    tileCount--;
}

// Function to initialize a tile with its texture and mesh
void TileMap::InitializeTile(Tile& tile) const
{
    switch (tile.type)
    {
    case TileType::Grass:
        tile.texture = grass;
        break;
    case TileType::Dirt:
        tile.texture = dirt;
        break;
    case TileType::Water:
        tile.texture = water;
        break;
    case TileType::Stone:
        tile.texture = stone;
        break;
    case TileType::StoneTile:
        tile.texture = stonetile;
        break;
    case TileType::WoodTile:
        tile.texture = woodtile;
		break;
    default:
        tile.texture = nullptr;
        break;
    }
}

// Function to initialize all tiles with its texture and mesh
void TileMap::InitializeTiles()
{
    for (Tile& tile : tiles)
    {
        InitializeTile(tile);
    }
}
//
//void TileMap::InitializeSquareMap(AEVec2 startingPosition, int startTile, int endTile)
//{
//    int tileIndex = 0;
//    for (int y = 0; y < 20; ++y)
//    {
//        for (int x = 0; x < 20; ++x, ++tileIndex)
//        {
//            // Add a new tile at the current position
//            // Skip tiles until we reach the startTile index
//            if (tileIndex < startTile) continue;
//            // Stop once we've reached the endTile index
//            if (tileIndex >= endTile) return;
//
//            // Tile loading logic remains the same
//            Tile& tile = AddTile();
//            tile.position = AEVec2{ startingPosition.x + x * TILE_SIZE, startingPosition.y + y * TILE_SIZE };
//            tile.type = TileType::StoneTile; // Consider varying types based on position or design
//            InitializeTile(tile);
//            // Update loading progress
//            // Inside InitializeSquareMap, when updating loading progress
//            LoadingManager::GetInstance().Update(static_cast<float>(tileIndex + 1)); // +1 if tileIndex starts at 0
//        }
//    }
//}



#pragma region Tile Editor
/**
 * @brief Edits the tiles in the TileMap based on user input. SHOULD BE REMOVED BEFORE FINAL BUILD.
 *
 * - Left Mouse Button: Adds or modifies a tile at the cursor's location.
 * - Right Mouse Button: Cycles through available tile types.
 * - F2 Key: Saves the current state of the map to a file and adds the total tile count at the beginning of the file.
 *
 * @param tileMap The TileMap to be edited.
 */
void TileMap::Tile_Editor()
{
    // Get the camera instance and its position and rotation
    Camera& camera = Camera::GetInstance();
    float camX, camY, camRotation;
    camera.GetPosition(camX, camY);
    camRotation = camera.GetRotation(); // Get the camera's rotation

    // Tile editor logic
    int mouseposX, mouseposY;
    AEInputGetCursorPosition(&mouseposX, &mouseposY);

    // Convert mouse position (In screen coordinates) to world position
    float worldX = ((mouseposX - AEGfxGetWinMaxX()) / camera.GetZoom()) + camX;
    float worldY = ((AEGfxGetWinMaxY() - mouseposY) / camera.GetZoom()) + camY;

    // Calculate cos and sin of rotation
    float cosRot = static_cast<float>(cos(camRotation));
    float sinRot = static_cast<float>(sin(camRotation));

    // Offset the camera back to the origin
    worldX -= camX;
    worldY -= camY;

    // Store the original world coordinates
    float originalWorldX = worldX;
    float originalWorldY = worldY;

    // Apply the rotation to the world coordinates
    worldX = cosRot * originalWorldX - sinRot * originalWorldY;
    worldY = sinRot * originalWorldX + cosRot * originalWorldY;

    // Apply the camera position back to the origin
    worldX += camX;
    worldY += camY;


    // Toggle the tile editor buttons
    if (AEInputCheckCurr(AEVK_LCTRL) && AEInputCheckTriggered(AEVK_W))
    {
        printf("Wall Editor: %d\n", wallEditor);
        wallEditor = !wallEditor;
    }
    if (wallEditor && AEInputCheckTriggered(AEVK_RBUTTON))
    {
        selectedWallType = (selectedWallType + 1) % static_cast<int>(WallType::NumWalls);
		printf("Selected wall type: %d\n", selectedWallType);
		return;
    }
    if (wallEditor && AEInputCheckTriggered(AEVK_LEFT))
    {
		selectedWallOrientation = (selectedWallOrientation + 1) % static_cast<int>(WallOrientation::NumOrientations);
		printf("Selected wall orientation: %d\n", selectedWallOrientation);
		return;
	}
    if (!wallEditor && AEInputCheckTriggered(AEVK_RBUTTON))
    {
        selectedTileType = (selectedTileType + 1) % static_cast<int>(TileType::NumTiles);
        printf("Selected tile type: %d\n", selectedTileType);
        return;
    }
    if (wallEditor && AEInputCheckCurr(AEVK_LBUTTON))
    {
        int wallIndex = GetWallIndex(worldX, worldY, static_cast<WallOrientation>(selectedWallOrientation));
        Walls* wall = nullptr;

        if (static_cast<WallType>(selectedWallType) != WallType::Empty && wallIndex == -1)
        {
            // Normalize the position to the nearest tile
            worldX = roundf(worldX / TILE_SIZE) * TILE_SIZE;
            worldY = roundf(worldY / TILE_SIZE) * TILE_SIZE;

            worldY = static_cast<float>(static_cast<int>(worldY / TILE_SIZE) * TILE_SIZE);
            // Add a new wall at the mouse position
            wall = &AddWall();
            wall->position = AEVec2{ worldX, worldY };
            wall->type = static_cast<WallType>(selectedWallType);
            wall->orientation = static_cast<WallOrientation>(selectedWallOrientation);
            InitializeWall(*wall);
            return;
        }
        else {
            if ((static_cast<WallType>(selectedWallType) != WallType::Empty) && (static_cast<WallType>(selectedWallType) != GetWall(wallIndex).type))
            {
                RemoveWall(wallIndex);
                // Normalize the position to the nearest tile
                worldX = roundf(worldX / TILE_SIZE) * TILE_SIZE;
                worldY = roundf(worldY / TILE_SIZE) * TILE_SIZE;

                worldY = static_cast<float>(static_cast<int>(worldY / TILE_SIZE) * TILE_SIZE);
                // Add a new wall at the mouse position
                wall = &AddWall();
                wall->position = AEVec2{ worldX, worldY };
                wall->type = static_cast<WallType>(selectedWallType);
                wall->orientation = static_cast<WallOrientation>(selectedWallOrientation);
                InitializeWall(*wall);
                return;
            }
            else if (static_cast<WallType>(selectedWallType) == WallType::Empty)
            {
                //  delete wall from vector
                RemoveWall(wallIndex);
                return;
            }
        }
    }

    if (!wallEditor && AEInputCheckCurr(AEVK_LBUTTON))
    {
        int tileIndex = GetTileIndex(worldX, worldY);
        Tile* tile = nullptr;

        if (tileIndex == -1)
        {
			// Normalize the position to the nearest tile
			worldX = roundf(worldX / TILE_SIZE) * TILE_SIZE;
			worldY = roundf(worldY / TILE_SIZE) * TILE_SIZE;

			// Add a new tile at the mouse position
			tile = &AddTile();
			tile->position = AEVec2{ worldX, worldY };
			tile->type = static_cast<TileType>(selectedTileType);
			InitializeTile(*tile);
			return;
		}
        else {
            if (GetTile(tileIndex).type != static_cast<TileType>(selectedTileType))
            {
				RemoveTile(tileIndex);
				// Normalize the position to the nearest tile
				worldX = roundf(worldX / TILE_SIZE) * TILE_SIZE;
				worldY = roundf(worldY / TILE_SIZE) * TILE_SIZE;

				// Add a new tile at the mouse position
				tile = &AddTile();
				tile->position = AEVec2{ worldX, worldY };
				tile->type = static_cast<TileType>(selectedTileType);
				InitializeTile(*tile);
				return;
			}
		}
    }



    // Save the map
    if (AEInputCheckTriggered(AEVK_F2))
    {
        FILE* file;
        errno_t err = fopen_s(&file, "Assets/map.dat", "wb");
        if (err == 0 && file)
        {
            fwrite(&tileCount, sizeof(tileCount), 1, file);
            fwrite(&wallCount, sizeof(wallCount), 1, file);
            // find the min x value in tilemap
            for (auto& tile : tiles)
            {
                if (tile.position.x < globalMinX)
                {
                    globalMinX = tile.position.x;
				}
                if (tile.position.x > globalMaxX)
                {
					globalMaxX = tile.position.x;
				}
                if (tile.position.y < globalMinY)
                {
					globalMinY = tile.position.y;
				}
                if (tile.position.y > globalMaxY)
                {
					globalMaxY = tile.position.y;
				}
			}

            fwrite(&globalMinX, sizeof(globalMinX), 1, file);
            fwrite(&globalMaxX, sizeof(globalMaxX), 1, file);
            fwrite(&globalMinY, sizeof(globalMinY), 1, file);
            fwrite(&globalMaxY, sizeof(globalMaxY), 1, file);

            for (auto& tile : tiles)
            {
                fwrite(&tile.position.x, sizeof(tile.position.x), 1, file);
                fwrite(&tile.position.y, sizeof(tile.position.y), 1, file);
                int type = static_cast<int>(tile.type);
                fwrite(&type, sizeof(type), 1, file);
            }

            for (auto& wall : walls)
            {
				fwrite(&wall.position.x, sizeof(wall.position.x), 1, file);
				fwrite(&wall.position.y, sizeof(wall.position.y), 1, file);
				int type = static_cast<int>(wall.type);
				fwrite(&type, sizeof(type), 1, file);
				int orientation = static_cast<int>(wall.orientation);
				fwrite(&orientation, sizeof(orientation), 1, file);
			}

            fclose(file);
        }
    }
}

// Function to unload shared textures and free tile meshes
void TileMap::Unload()
{
    // Free the tile mesh
    AEGfxMeshFree(tileMesh);
    tileMesh = nullptr;

    if (grass)
    {
        AEGfxTextureUnload(grass);
        grass = nullptr;
    }
    if (dirt)
    {
        AEGfxTextureUnload(dirt);
        dirt = nullptr;
    }
    if (water)
    {
        AEGfxTextureUnload(water);
        water = nullptr;
    }
    if (stone)
    {
        AEGfxTextureUnload(stone);
        stone = nullptr;
    }
    if (stonetile)
    {
        AEGfxTextureUnload(stonetile);
        stonetile = nullptr;
    }
    if (woodtile)
    {
		AEGfxTextureUnload(woodtile);
		woodtile = nullptr;
	}
    if (lightwalltop)
    {
        AEGfxTextureUnload(lightwalltop);
        lightwalltop = nullptr;
    }
    if (lightwallbottom)
    {
        AEGfxTextureUnload(lightwallbottom);
        lightwallbottom = nullptr;
    }
    if (lightwallleft)
    {
        AEGfxTextureUnload(lightwallleft);
        lightwallleft = nullptr;
    }
    if (lightwallright)
    {
        AEGfxTextureUnload(lightwallright);
        lightwallright = nullptr;
    }
    if (woodwalltop)
    {
		AEGfxTextureUnload(woodwalltop);
		woodwalltop = nullptr;
	}
    if (woodwallbottom)
    {
        AEGfxTextureUnload(woodwallbottom);
        woodwallbottom = nullptr;
    }
    if (woodwallleft)
    {
        AEGfxTextureUnload(woodwallleft);
        woodwallleft = nullptr;
    }
    if (woodwallright)
    {
        AEGfxTextureUnload(woodwallright);
        woodwallright = nullptr;
    }

    for (auto& tile : tiles)
    {
        tile.texture = nullptr;
    }
    tiles.clear(); // Clear the vector of tiles
    for (auto& wall : walls)
    {
        wall.texture = nullptr;
    }
    walls.clear(); // Clear the vector of walls
}

void TileMap::LoadFromFile(const char* filename)
{
    if (tileMesh == nullptr) {
        AEGfxMeshStart();
        AEGfxTriAdd(
            -0.5f, -0.5f, 0xFFFFFFFF, 0.0f, 1.0f,
            0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
            -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);

        AEGfxTriAdd(
            0.5f, -0.5f, 0xFFFFFFFF, 1.0f, 1.0f,
            0.5f, 0.5f, 0xFFFFFFFF, 1.0f, 0.0f,
            -0.5f, 0.5f, 0xFFFFFFFF, 0.0f, 0.0f);
        tileMesh = AEGfxMeshEnd();
        AE_ASSERT_MESG(tileMesh, "Failed to create tile mesh.");
    }
    FILE* file;
	errno_t err = fopen_s(&file, filename, "rb");
    if (err == 0 && file)
    {
		// Clear the current tiles
		tiles.clear();
		walls.clear();
		// Read the tile count
		fread(&tileCount, sizeof(tileCount), 1, file);
		fread(&wallCount, sizeof(wallCount), 1, file);
        //// Get the min and max x and y
        fread(&globalMinX, sizeof(globalMinX), 1, file);
        fread(&globalMaxX, sizeof(globalMaxX), 1, file);
        fread(&globalMinY, sizeof(globalMinY), 1, file);
        fread(&globalMaxY, sizeof(globalMaxY), 1, file);
		// Read the tiles
        for (int i = 0; i < tileCount; ++i)
        {
			Tile tile;
			fread(&tile.position.x, sizeof(tile.position.x), 1, file);
			fread(&tile.position.y, sizeof(tile.position.y), 1, file);
			int type;
			fread(&type, sizeof(type), 1, file);
			tile.type = static_cast<TileType>(type);
			tiles.push_back(tile);
		}
        for (int i = 0; i < wallCount; ++i)
        {
			Walls wall;
			fread(&wall.position.x, sizeof(wall.position.x), 1, file);
			fread(&wall.position.y, sizeof(wall.position.y), 1, file);
			int type;
			fread(&type, sizeof(type), 1, file);
			wall.type = static_cast<WallType>(type);
			int orientation;
			fread(&orientation, sizeof(orientation), 1, file);
			wall.orientation = static_cast<WallOrientation>(orientation);
			walls.push_back(wall);
		}
		fclose(file);
        InitializeTiles();
        InitializeWalls();
	}
}



int TileMap::GetTileIndex(float x, float y)
{
    // Iterate through the tiles and check if the mouse is within the bounds of a tile
    int index = 0;
    for (auto& tile:tiles)
    {
        if (x >= tile.position.x - TILE_SIZE / 2 && x <= tile.position.x + TILE_SIZE / 2 &&
            y >= tile.position.y - TILE_SIZE / 2 && y <= tile.position.y + TILE_SIZE / 2)
        {
            return index;
        }
        index++;
    }
    return -1;
}   



// Get WAll index based on x and y position and orientation
int TileMap::GetWallIndex(float x, float y, WallOrientation orientation)
{
	// Iterate through the walls and check if the mouse is within the bounds of a wall
	int index = 0;
    for (auto& wall : walls)
    {
        if (x >= wall.position.x - TILE_SIZE / 2 && x <= wall.position.x + TILE_SIZE / 2 &&
            y >= wall.position.y - TILE_SIZE / 2 && y <= wall.position.y + TILE_SIZE / 2 &&
            wall.orientation == orientation)
        {
			return index;
		}
		index++;
	}
	return -1;
}

// Add a wall to the tilemap
Walls& TileMap::AddWall()
{
	walls.emplace_back();
	++wallCount;
	return walls.back();
}
// Remove a wall from the tilemap
void TileMap::RemoveWall(int index)
{
	if (index < 0 || index > wallCount - 1) {
		// Index out of range
		return;
	}
    // Unassign texture
    walls[index].texture = nullptr;
	// Remove the tile from the vector
	walls.erase(walls.begin() + index);
	// Decrement
	wallCount--;
}


void TileMap::RemoveWall(Walls& wall)
{
    // Unassign texture
    wall.texture = nullptr;

    // Iterate through walls to find the wall and remove it
    for (int i = 0; i < wallCount; ++i)
    {
        if (&wall == &walls[i])
        {
			walls.erase(walls.begin() + i);
			break;
		}
	}
    // Decrement
    --wallCount;
}


void TileMap::InitializeWalls() // assuming that position, orientation and type are already set
{
    for (Walls& wall : walls)
    {
        InitializeWall(wall);
    }
}
void TileMap:: InitializeWall(Walls& wall)
{
    if (wall.type == WallType::LightWall)
    {
        switch (wall.orientation)
        {
        case WallOrientation::Top:
            wall.texture = lightwalltop;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y + TILE_SIZE / 4 };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y + TILE_SIZE / 2 };
            break;
        case WallOrientation::Bottom:
            wall.texture = lightwallbottom;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y - TILE_SIZE / 4 };
            break;
        case WallOrientation::Left:
            wall.texture = lightwallleft;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x - TILE_SIZE / 4, wall.position.y + TILE_SIZE / 2 };
            break;
        case WallOrientation::Right:
            wall.texture = lightwallright;
            wall.aabb.min = AEVec2{ wall.position.x + TILE_SIZE / 4, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y + TILE_SIZE / 2 };
            break;
        default:
            wall.texture = nullptr;
            wall.aabb = { 0,0 };
            break;
        }
    }
    else if (wall.type == WallType::WoodWall)
    {
        switch (wall.orientation)
        {
        case WallOrientation::Top:
            wall.texture = woodwalltop;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y + TILE_SIZE / 2 };
            break;
        case WallOrientation::Bottom:
            wall.texture = woodwallbottom;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y };
            break;
        case WallOrientation::Left:
            wall.texture = woodwallleft;
            wall.aabb.min = AEVec2{ wall.position.x - TILE_SIZE / 2, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x, wall.position.y + TILE_SIZE / 2 };
            break;
        case WallOrientation::Right:
            wall.texture = woodwallright;
            wall.aabb.min = AEVec2{ wall.position.x, wall.position.y - TILE_SIZE / 2 };
            wall.aabb.max = AEVec2{ wall.position.x + TILE_SIZE / 2, wall.position.y + TILE_SIZE / 2 };
            break;
        }
    }
    else
    {
		wall.texture = nullptr;
		wall.aabb = { 0, 0 };
	}
}

//void TileMap::LoadWalls()
//{
//    // Calculate the starting position so that the center of the grid is at the origin
//    AEVec2 startPosition = AEVec2{ -10 * TILE_SIZE, -10 * TILE_SIZE };
//
//    // Load horizontal walls (top and bottom)
//    for (int x = 0; x < 20; ++x)
//    {
//        // Top wall
//        Walls& wallTop = AddWall();
//        wallTop.position = AEVec2{ startPosition.x + x * TILE_SIZE, startPosition.y };
//        wallTop.orientation = WallOrientation::Bottom;
//        wallTop.type = WallType::LightWall;
//
//        // Bottom wall
//        Walls& wallBottom = AddWall();
//        wallBottom.position = AEVec2{ startPosition.x + x * TILE_SIZE, startPosition.y + 19 * TILE_SIZE };
//        wallBottom.orientation = WallOrientation::Top;
//        wallBottom.type = WallType::LightWall;
//    }
//
//    // Load vertical walls (left and right)
//    for (int y = 0; y < 20; ++y)
//    {
//        // Left wall
//        Walls& wallLeft = AddWall();
//        wallLeft.position = AEVec2{ startPosition.x, startPosition.y + y * TILE_SIZE };
//        wallLeft.orientation = WallOrientation::Left;
//        wallLeft.type = WallType::LightWall;
//
//        // Right wall
//        Walls& wallRight = AddWall();
//        wallRight.position = AEVec2{ startPosition.x + 19 * TILE_SIZE, startPosition.y + y * TILE_SIZE };
//        wallRight.orientation = WallOrientation::Right;
//        wallRight.type = WallType::LightWall;
//    }
//    InitializeWalls();
//}



bool TileMap::CheckWallCollision(Player& gameobj)
{
    for (Walls& wall : walls)
    {
        float firstTImeCheck = 0;
        if (CollisionIntersection_RectRect(wall.aabb, {0,0}, gameobj.boundingBox, gameobj.velCurr, firstTImeCheck))
		{
			return true;
		}
    }
    return false; // No collision
}



bool TileMap::CheckWallCollisionX(Player& gameobj)
{
    for (Walls& wall : walls)
    {
        float firstTImeCheck = 0;
        if (CollisionIntersection_RectRect(wall.aabb, { 0,0 }, gameobj.boundingBox, { gameobj.velCurr.x, 0 }, firstTImeCheck))
        {
            return true;
        }
    }
    return false; // No collision
}


bool TileMap::CheckWallCollisionY(Player& gameobj)
{
    for (Walls& wall : walls)
    {
		float firstTImeCheck = 0;
        if (CollisionIntersection_RectRect(wall.aabb, { 0,0 }, gameobj.boundingBox, { 0, gameobj.velCurr.y }, firstTImeCheck))
        {
			return true;
		}
	}
	return false; // No collision
}