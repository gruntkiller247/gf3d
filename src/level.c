#include <simple_json.h>
#include <simple_logger.h>

#include "gfc_primitives.h"
#include "gf3d_mesh.h"
#include "gf3d_obj_load.h"
#include "gfc_matrix.h"

#include "level.h"
#include "wall.h"
#include "tile.h"
#include "enemy.h"
#include "glass.h"

typedef struct
{
	int x;
	int y;
	int depth;
}Room;

static Level* theLevel = NULL;
static Uint8 maxDepth = 4;

Level* levelLoadTest();

void setLevel(Level* inLevel);
GFC_List* makeRoom(Uint8 isCustom, Uint16 roomSize, Uint16 xBounds, Uint16 yBounds, Uint8 depth, Uint8 direction);
int validateRooms(GFC_List* rooms, Room* compareDoor);

//Custom level stuff
static Uint8 depthDungeon = 3;
static Uint8 roomSizeDungeon = 3;

static Uint8 canSpawners = 1;
static Uint8 canFreeze = 1;
static Uint8 canGravity = 1;
static Uint8 canFling = 1;
static Uint8 canQuake = 1;


Level* levelNew()
{
	Level* level;
	/*
	level = gfc_allocate_array(sizeof(Level), 1);
	if (!level)
	{
		slog("Failed to allocate level data!");
	}
	*/
	slog("Trying to make a level!");
	level = malloc(sizeof(Level));

	if (!level)
	{
		slog("Someting went wrong!");
		return;
	}


	//Boilerplate stuff

	//Read LevelLoad to get JSON stuff!
	level->minRoomSize = 3;
	level->maxRoomSize = 10;

	//gfc_matrix4_identity(level->terrainMatrix);

	//Hard Coded bounds for now
	level->bounds = gfc_box(-10000,-10000,-10,100000,100000,50);
	
	level->backgroundMusic = NULL;
	level->sunPos = gfc_vector3d(0, 0, 0);
	level->ambientColor = gfc_vector4d(1,1,1,0.25);

	setLevel(level);

	//DO THING HERE!
	slog("Created a level!");
	return level;
}

Level* levelLoad(const char* filename)
{
	SJson *json;
	SJson* data;
	const char* str;
	Level* level;
	level = levelNew();

	if (!level)
	{
		slog("Failed to create a new level!");
		return;
	}

	json = sj_load(filename);

	if (!json)
	{
		slog("Failed to load JSON!");
		goto fail;
	}

	level->json = json;

	data = sj_object_get_value(json,"level");

	/*
	str = sj_object_get_string(data, "sky");

	if (str)
	{
		level->sky = model_load(str);

		if (level->sky)
		{
			gfc_line_cpy(level->skyFile, str);
			slog("Level skybox loaded!");
		}
		else
		{
			slog("Failed to find Level Skybox!");
		}
	}
	else
	{
		slog("Failed to find skybox for level! Make sure to add the fail if you do not have skyboxs implmented!");
		
		//goto fail;
	}
	*/

	str = sj_object_get_string(data, "terrain");

	if (str)
	{
		//Do Terrain stuff!
		//Drunkard walking!
	}

	str = sj_object_get_string(data, "music");

	if (str)
	{
		//Do music stuff!
		//gfc_sound(load_music);
		//Mix_PlayMusic(the music thing)
	}


	theLevel = level;
	return level;


	fail:
	//FREE THINGS HERE! CHECK IF EXIST!
	if (json)
	{
		sj_free(json);
	}

	if (level)
	{
		levelFree(level);
	}
	//Do JSON STUFF HERE!
}

void levelFree(Level* level)
{
	if (!level)
	{
		return;
	}

	//model_free(level->sky);
	//model_free(level->terrain);

	if (level->floorPlan)
	{
		slog("Floor plan needs to free tiles!");
		gfc_list_delete(level->floorPlan);
		free(level->floorPlan);
		level->floorPlan = NULL;
	}

	
	if (level->backgroundMusic)
	{
		Mix_HaltMusic();
		Mix_FreeMusic(level->backgroundMusic);

	}

	sj_free(level->json);

	free(level);

}

void levelDraw(Level* level)
{
	int c = 0;
	int x, y;
	int z = 0;
	GFC_Matrix4 mat;
	
	
	//Model* test;

	//test = model_load("models/Cube/Cube.json");

	if (!level)
	{
		return;
	}

	gfc_matrix4_identity(mat);
	
	//slog("sizeMax: %i", level->sizeMax);
	
	for (c = 0; c < level->sizeMax; c++)
	{

		x = c % level->width;
		y = c / level->width;

		//slog("\nX pos: %i\nY pos: %i\nZ pos: %i",x,y,z);
		
		//Vector3 = x,y,z
		//At some point need to add the size of the bounds

		z += 1;

		//Switch statement to see what tile type to draw later
		//level->floorPlan->elements[c];
		

		//gfc_matrix4_make_translation(mat,*temp);

		//spawnWall(gfc_vector3d(x * 2, y * 2, z) , level->floor);
		//gf3d_model_queue_render(level->floor, mat ,GFC_COLOR_WHITE);
	}

	//modelqueuerender sky   level->sky,id,gfc_white
	//model queue render terrain   level->terrain, level->terrain matrix, ?
}

/*Keyhoe Broke - might be working now ?
Uint8 levelLineTest(Level* level, GFC_Edge3D edge, GFC_Vector3D *contactpoint)
{
	Mesh* mesh;
	MeshPrimitive *prim;
	ObjData *obj;
	int i, c, j;
	GFC_Triangle3D t;
	GFC_Vector3D out = { -1 };


	if (!level)
	{
		return -1;
	}

	/*c = gfc_list_count(level->terrain->mesh->primitives);

	for (i = 0; i < c; i++)
	{
		prim = gfc_list_nth(level->terrain->mesh->primitives,i);

		if (!prim)
		{
			continue;
		}
		if (!prim->objData)
		{
			continue;
		}


		
		for (j = 0; j < prim->objData->face_count; j++)
		{
			t.a = prim->objData->faceVertices[prim->objData->outFace[j].verts[0]].vertex;
			t.b = prim->objData->faceVertices[prim->objData->outFace[j].verts[1]].vertex;
			t.c = prim->objData->faceVertices[prim->objData->outFace[j].verts[2]].vertex;
			
			if (gfc_triangle_edge_test(edge, t, &out))
			{
				
				if (contactpoint)
				{
					*contactpoint = out;
				}
					
				return 1;
			}
		}
	}
	

	//Failed to hit anything
	return 0;
	
}

*/

Level* getLevel()
{
	return theLevel;
}

Level* levelLoadTest()
{
	Level* level;
	GFC_List* floor;
	GFC_List* row;
	int c, d;
	int x = 0, y = 0;
	int z = -10;
	int sizeMax, size, widthLevel, heightLevel;
	int rdNum;

	Entity* tempTile;
	
	level = levelNew();

	if (!level)
	{
		slog("Failed to create the level!");
		return NULL;
	}
	
	//2D -> 1D
	//int index = y * width + x;

	//1D -> 2D
	//int x = index % width;
	//int y = index / width;
	
	int width = 20, height = 20;
	
	sizeMax = width * height;

	level->sizeMax = sizeMax;
	level->width = width;
	level->height = height;

	level->minRoomSize = 5;
	level->maxRoomSize = 5;
	
	level->floorPlan = gfc_list_new_size(sizeMax);

	if (!level->floorPlan)
	{
		slog("Failed to create array for floorplan!");
		goto fail;
	}

	for (c = 0; c < sizeMax; c++)
	{
		rdNum = rand() % (20 - 1 + 1) + 1;
		//rdNum = 4;

		if (rdNum == 1)
		{
			//slog("FREEZING!");
			tempTile = tileEntityNew(TT_FREEZE, gfc_vector3d(x, y, z));
			
		}
		else if (rdNum == 2)
		{
			tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(x, y, z));
			//tempTile = tileEntityNew(TT_ENEMY_SPAWNER, gfc_vector3d(x, y, z));
		}
		else if (rdNum == 3)
		{
			tempTile = tileEntityNew(TT_GRAVITY, gfc_vector3d(x, y, z));
		}
		else if (rdNum == 4)
		{
			tempTile = tileEntityNew(TT_QUAKE, gfc_vector3d(x, y, z));
		}
		else if (rdNum == 5)
		{
			tempTile = tileEntityNew(TT_FLING, gfc_vector3d(x, y, z));
		}
		else
		{
			tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(x, y, z));
		}


		

		if (!tempTile)
		{
			slog("Failed tempTile");
			goto fail;
		}

		x += tempTile->bounds.w;

		
		if (c != 0 && (c+1) % width == 0)
		{
			x = 0;
			y += tempTile->bounds.h;
		}
		
		//y = tempTile->bounds.y + tempTile->bounds.h;

		//slog("\nX pos: %i\nY pos: %i\nZ pos: %i", x, y, z);
		//Create each entity based on the json map read/RNG. For now everything is just default tile
		gfc_list_append(level->floorPlan, tempTile);
		//slog("X: %i", x);
		
		
	}

	slog("Floorplan created.\nSize: %i\nWidth: %i\nHeight: %i",sizeMax,level->width,level->height);
	
	//Load the floorplan
	

	return level;
	
fail:

	if (level->floorPlan)
	{
		free(floor);
	}

	if (level)
	{
		levelFree(level);
	}


}

/*
	LEVEL IS MAKING THE ASSUMPTION THAT THE ROOM IS ALWAYS AN ODD NUMBER AND THE TILESET IS ALWAYS A SQUARE!
*/
Level* genTest()
{
	Level* level;
	Entity* tempTile;
	//Entity* floorTile;
	Uint16 sizeMax;

	Uint8 roomSize;
	//Uint8 maxDepth;

	Uint16 xBounds,yBounds = 0;
	//Door and floor are the same size!

	Uint8 c, d, z = 0;

	//GFC_Vector3D direction = {0};
	Uint8 numDoors = 0;
	Uint8 end = 0;

	Uint8 count = 0;

	int cx = 0, cy = 0; //Current position of where I am walking
	int lx = 0, ly = 0; //Last position I was at
	Uint32 cDepth = 0;

	GFC_List* rooms = gfc_list_new();
	Room* room;
	Uint8 walkDir = 0; //The direction I starting walking on this snake!
	Uint8 lastDir = 0; //Last Direction I drunk walked
	Uint8 rnum = 0;  //Current Direction to drunk walk
	Uint8 lastDirDiag = 0;

	level = levelNew();

	if (!level)
	{
		slog("Failed to make a Level!");
		return NULL;
	}

	slog("Starting level generation!");

	tempTile = tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(0, 0, 0));;
	tempTile->_inUse = 0;
	xBounds = tempTile->bounds.w;
	yBounds = tempTile->bounds.h;
	
	roomSize = 5; //Currently both the X and Y

	level->roomSize = roomSize;
	//Door tile is floor tile but black!

	makeRoom(0, roomSize,xBounds,yBounds, cDepth,D_NONE);
	cDepth++;

	room = malloc(sizeof(Room));
	
	if (!room)
	{
		slog("Failed to make starting platform!");
		gfc_list_delete(rooms);
		return;
	}
	
	room->x = 0;
	room->y = 0;
	room->depth = 0;

	gfc_list_append(rooms, room);

	//makeRoom(level, roomSize, xBounds, yBounds, 1, D_NORTH);
	//makeRoom(level, roomSize, xBounds, yBounds, 1, D_NORTHEAST);

	//end = 2;

	while (!end)
	{
		//1,3,5, or 7

		if (!lastDir)
		{
			//If this is my first step, I can never walk to a D_NONE!
			rnum = rand() % 4;
			//walkDir = rnum;
		}
		else
		{
			rnum = rand() % 4;

			/*
			while (rnum == lastDir)
			{
				rnum = rand() % 4;
			}
			*/
		}
		lx = cx;
		ly = cy;

		switch (rnum)
		{
			case 1:
				rnum = D_NORTH;
				cx++;
				break;

			case 2:
				rnum = D_EAST;
				cy--;
				break;

			case 3:
				rnum = D_SOUTH;;
				cx--;
				break;

			default:
				rnum = D_WEST;
				cy++;
				break;
		}

		if (abs(cx) >= maxDepth || abs(cy) >= maxDepth)
		{
			slog("We have gone far enough!");
			slog("CX: %d CY: %d", cx, cy);
			//This where I need to reset to 0,0 and choose a new 'door' to walk through
			end = 1;
		}


		room = malloc(sizeof(Room));

		if (!room)
		{
			slog("Failed to make door!");
			gfc_list_delete(rooms);
			return;
		}

		room->x = cx;
		room->y = cy;

		slog("CX: %d CY: %d", cx, cy);
		//slog("rnum: %d", rnum);
		//slog("Last Dir: %d", lastDir);
		slog("Depth: %d\n\n", cDepth);

		if (validateRooms(rooms, room))
		{
			//Make door
			//Keep walking then 
			// pick a direction that is not the same as the way we just were walking
			gfc_list_append(rooms, room);


			//Need to check if the room should be spawned diagonolly!
			if (!lastDirDiag && cx != 0 && cy != 0)
			{
				//It is diagonal
				//Need to figure out in what direction
				cDepth = max(abs(cx), abs(cy));//abs(cx) + abs(cy); //max(cx, cy); //max(abs(cx), abs(cy));

				if (cDepth == 0)
				{
					slog("We have a diagonal issue!");
					end = 1;
				}
				else
				{
					room->depth = cDepth;
					lastDirDiag = 1;
				}



				if (cx > 0)
				{
					//North

					if (cy > 0)
					{
						//North West
						makeRoom(0, roomSize, xBounds, yBounds, cDepth, D_NORTHWEST);
					}
					else
					{
						//North East
						makeRoom(0, roomSize, xBounds, yBounds, cDepth, D_NORTHEAST);
					}
				}
				else
				{
					//South

					if (cy > 0)
					{
						//South West
						makeRoom(0, roomSize, xBounds, yBounds, cDepth, D_SOUTHWEST);
					}
					else
					{
						//South East
						makeRoom(0, roomSize, xBounds, yBounds, cDepth, D_SOUTHEAST);
					}
				}
			}
			else
			{
				//It is horizontal/vertical, dir does not change
				cDepth = abs(cx) + abs(cy);

				if (cDepth == 0)
				{
					slog("We have an issue! Ending walk!");
					slog("cx: %d cy: %d",cx,cy);
					end = 1;
				}
				else
				{
					room->depth = cDepth;
					lastDirDiag = 0;

					makeRoom(0, roomSize, xBounds, yBounds, cDepth, rnum);
				}

			}

			
			lastDir = rnum;
		}
		else
		{
			//We are done walking because we stepped on ourself or hit max depth
			slog("WE HIT THE END CONDITION FOR THE DRUNK WALK!");
			end = 1;
		}


		

		//makeRoom(level, roomSize, xBounds, yBounds, cDepth, rnum);
		
		if (end == 1)
		{
			count++;
			if (count < 4)
			{
				end = 0;
				cx = 0;
				cy = 0;
				cDepth = 0;
			}
			else
			{

			}

		}
	};


	level->sunPos = gfc_vector3d(0, 0, 40);
	level->ambientColor = gfc_vector4d(1, 1, 1, 0.55);
	//level->floorPlan = rooms;
	return level;
}

/*
	Checks if 2 rooms occupy the same spot in world space.
	If they do, returns 0
	Otherwise returns 1
*/
int validateRooms(GFC_List* rooms, Room* compareDoor)
{
	Uint16 c = 0;
	Room* currentDoor;

	if (!rooms)
	{
		slog("No doors pointer!");
		return 0;
	}

	if (!compareDoor)
	{
		slog("NO DOOR TO COMPARE!");
		return 0;
	}

	for (c = 0; c < gfc_list_get_count(rooms); c++)
	{
		if (gfc_list_get_nth(rooms,c))
		{
			currentDoor = (Room*)gfc_list_get_nth(rooms, c);

			if (currentDoor->x == compareDoor->x && currentDoor->y == compareDoor->y && currentDoor->depth == compareDoor->depth)
			{
				slog("Rooms have collided!");
				slog("Current: x: %d y: %d d: %d",currentDoor->x,currentDoor->y,currentDoor->depth);
				slog("Compare: x: %d y: %d d: %d",compareDoor->x,compareDoor->y,compareDoor->depth);

				return 0;
			}
		}
	}

	return 1;
}

/*
	Room size is a uniform square size: IE 5x5, 7x7. Assumption is the room size is ODD!
	xBounds + yBounds are the bounds.w,h of the tile's mesh and are used for placing the tile in the correct spot in the level!
	Depth is used to determine if a door should be made or not. Rolls a die. At depth of maxDepth no doors are made!
	Scale is a vec3 that is added to the position of each tile.
*/
GFC_List* makeRoom(Uint8 isCustom, Uint16 roomSize, Uint16 xBounds, Uint16 yBounds, Uint8 depth, Uint8 direction)
{
	Uint8 c, d,z = 0;
	Entity* tempTile;
	
	Uint8 dof = 0;
	Uint8 once = 0;
	Uint16 bonus = 0;
	int tempXBounds = 0;
	int tempYBounds = 0;
	Uint8 invert = 0;
	Uint8 numDoors = 0;
	Uint8 rdNum;
	Uint8 tileType = 0;
	Uint8 count = 0;

	GFC_List* doors;

	doors = gfc_list_new();

	if (!doors)
	{
		slog("Failed to make doors return list!");
		return NULL;
	}

	bonus = ((roomSize * xBounds) + ((roomSize + 1) / 2)) * (depth);
	switch (direction)
	{
	case D_NONE:
		//Spawning at 0,0

		break;

	case D_NORTH:
		tempXBounds = bonus;
		break;

	case D_NORTHEAST:
		tempXBounds = bonus;
		tempYBounds = -1 * bonus;
		break;

	case D_EAST:
		tempYBounds = -1 * bonus;
		break;

	case D_SOUTHEAST:
		tempXBounds = -1 * bonus;
		tempYBounds = -1 * bonus;
		break;

	case D_SOUTH:
		tempXBounds = -1 * bonus;
		break;

	case D_SOUTHWEST:
		tempXBounds = -1 * bonus;
		tempYBounds = bonus;
		break;

	case D_WEST:
		tempYBounds = bonus;
		break;

	case D_NORTHWEST:
		tempYBounds = bonus;
		tempXBounds = bonus;
		break;



	default:
		slog("makeRoom given a weird direction!");

		return;
	}


	//bonus = 55;
	//bonus = ((wid of tile * size of room) + (wid of tile /2)) * depth
	//Unsure of depth
	
	
	//slog("\n\nBonus: %d \n\n", bonus);
	//slog("\n\n\n\n\BonusX: %d\n BonusY: %d", tempXBounds,tempYBounds);

	if (direction == D_NONE)
	{
		//bonus = ((roomSize * xBounds) + ((roomSize + 1) / 2));
		for (c = 0; c < roomSize; c++)
		{
			for (d = 0; d < roomSize; d++)
			{
				//z++;
				if (c == 0 && d == (roomSize / 2))
				{
					dof = 1;
				}
				else if (c == roomSize / 2 && (d == 0 || d == roomSize / 2 || d == roomSize - 1))
				{
					//slog("\n C: %d D:%d \n", c, d);

					if (c != d)
					{
						//slog("INSIDE!");
						dof = 1;
					}
					else
					{
						dof = 0;
					}

				}
				else if (c == roomSize - 1 && d == roomSize / 2)
				{
					dof = 1;
				}
				else
				{
					dof = 0;
				}

				if (!dof)
				{
					//slog("Making Floor: %d,%d,%d", c, d, z);
					//slog("Making Floor: %d,%d,%d", c + xBounds, d + yBounds, z);
					if (xBounds < 0 && yBounds < 0)
					{
						//slog("\n\n\n\n\nHERE! : %d and %d",(( -1 * c) + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d((-1 * c) + xBounds, (-1 * d) + yBounds, z));
					}
					else if (xBounds < 0)
					{
						//slog("\n\n\n\n\nHERE! : %d and %d", (( -1 * c) + xBounds), d + yBounds);
						tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d((-1 * c) + xBounds, d + yBounds, z));
					}
					else if (yBounds < 0)
					{
						//slog("\n\n\n\n\nHERE! : %d and %d", (c + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(c + xBounds, (-1 * d) + yBounds, z));
					}
					else
					{
						tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(c + xBounds, d + yBounds, z));
					}
					
				}
				else
				{
					//slog("Making Door: %d,%d,%d", c, d, z);
					//slog("Making Door: %d,%d,%d", c + xBounds, d + yBounds, z);
					if (xBounds < 0 && yBounds < 0)
					{
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d((-1 * c) + xBounds, (-1 * d) + yBounds, z));
					}
					else if (xBounds < 0)
					{
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d((-1 * c) + xBounds, d + yBounds, z));
					}
					else if (yBounds < 0)
					{
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d(c + xBounds, (-1 * d) + yBounds, z));
					}
					else
					{
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d(c + xBounds, d + yBounds, z));
					}

					//gfc_list_append(doors,);
				}


				if (!tempTile)
				{
					slog("Failed to make a floor tile of some kind!");
					return NULL;
				}


				yBounds += tempTile->bounds.h;
				//gfc_list_append(level->floorPlan, tempTile);

			}
			//slog("---------------------------------------------------------");



			xBounds += tempTile->bounds.w;
			yBounds = tempTile->bounds.h;


		}
		//slog("-------------------------------------------------------------------------------------------");
	}
	else
	{
		//Not the centerpoint of the map
		//I need to scale myself from the center
		//Add the size of the room, bounds.w and bounds.h + size of room

		//Current assumption is putting one room to the left of spawn!

		//Player's view on spawn from current setup!
		//     +x
		//  +y  * -y
		//     -x
		

		for (c = 0; c < roomSize; c++)
		{
			for (d = 0; d < roomSize; d++)
			{
				//z++;
				if (c == 0 && d == (roomSize / 2))
				{
					dof = 1;
				}
				else if (c == roomSize / 2 && (d == 0 || d == roomSize / 2 || d == roomSize - 1))
				{
					//slog("\n C: %d D:%d \n", c, d);

					if (c != d)
					{
						//slog("INSIDE!");
						dof = 1;
					}
					else
					{
						dof = 0;
					}

				}
				else if (c == roomSize - 1 && d == roomSize / 2)
				{
					dof = 1;
				}
				else
				{
					dof = 0;
				}

				if (!dof || depth >= maxDepth)
				{

					if (isCustom)
					{
						rdNum = rand() % (8 - 1 + 1) + 1;
						//slog("RDNUM: %d", rdNum);

						if (rdNum == 1)
						{
							//slog("FREEZING!");
							tileType = TT_FREEZE; //tileEntityNew(TT_FREEZE, gfc_vector3d(x, y, z));

						}
						else if (rdNum == 2)
						{
							if (canGravity)
								tileType = TT_GRAVITY;//tempTile = tileEntityNew(TT_GRAVITY, gfc_vector3d(x, y, z));
							else
								goto floor;
						}
						else if (rdNum == 3)
						{
							if(canSpawners)
								tileType = TT_ENEMY_SPAWNER;
							else
								goto floor;
						}
						else if (rdNum == 4)
						{
							if(canQuake)
								tileType = TT_QUAKE;//tempTile = tileEntityNew(TT_QUAKE, gfc_vector3d(x, y, z));
							else
								goto floor;
						}
						else if (rdNum == 5)
						{
							if(canFling)
								tileType = TT_FLING;//tempTile = tileEntityNew(TT_FLING, gfc_vector3d(x, y, z));
							else
								goto floor;
						}
						else
						{
							floor:
							tileType = TT_FLOOR;//tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(x, y, z));
						}
					}
					else
					{
						rdNum = rand() % (8 - 1 + 1) + 1;
						slog("RDNUM: %d", rdNum);

						if (rdNum == 1)
						{
							//slog("FREEZING!");
							tileType = TT_FREEZE; //tileEntityNew(TT_FREEZE, gfc_vector3d(x, y, z));

						}
						else if (rdNum == 2)
						{
							tileType = TT_GRAVITY;//tempTile = tileEntityNew(TT_GRAVITY, gfc_vector3d(x, y, z));
						}
						else if (rdNum == 3)
						{
							tileType = TT_ENEMY_SPAWNER;
						}
						else if (rdNum == 4)
						{
							tileType = TT_QUAKE;//tempTile = tileEntityNew(TT_QUAKE, gfc_vector3d(x, y, z));
						}
						else if (rdNum == 5)
						{
							tileType = TT_FLING;//tempTile = tileEntityNew(TT_FLING, gfc_vector3d(x, y, z));
						}
						else
						{
							tileType = TT_FLOOR;//tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(x, y, z));
						}
					}
					//slog("Making Floor: %d,%d,%d", c, d, z);
					//slog("Making Floor: %d,%d,%d", c + xBounds, d + yBounds, z);


					if (xBounds < 0 && yBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", ((-1 * c) + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(tileType, gfc_vector3d((-1 * c) - xBounds - tempXBounds, (-1 * d) - yBounds - tempYBounds, z));
					}
					else if (xBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", ((-1 * c) + xBounds), d + yBounds);
						tempTile = tileEntityNew(tileType, gfc_vector3d((-1 * c) - xBounds - tempXBounds, d + yBounds, z));
					}
					else if (yBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", (c + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(tileType, gfc_vector3d(c + xBounds, (-1 * d) - yBounds - tempYBounds, z));
					}
					else
					{
						tempTile = tileEntityNew(tileType, gfc_vector3d(c + xBounds + tempXBounds, d + yBounds + tempYBounds, z));
					}
				}
				else
				{
					//slog("Making Door: %d,%d,%d", c, d, z);
					//slog("Making Door: %d,%d,%d", c + xBounds, d + yBounds, z);
					if (xBounds < 0 && yBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", ((-1 * c) + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d((-1 * c) - xBounds - tempXBounds, (-1 * d) - yBounds - tempYBounds, z));
					}
					else if (xBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", ((-1 * c) + xBounds), d + yBounds);
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d((-1 * c) - xBounds - tempXBounds, d + yBounds, z));
					}
					else if (yBounds < 0)
					{
						slog("\n\n\n\n\nHERE! : %d and %d", (c + xBounds), (-1 * d) + yBounds);
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d(c + xBounds, (-1 * d) - yBounds - tempYBounds, z));
					}
					else
					{
						tempTile = tileEntityNew(TT_DOOR, gfc_vector3d(c + xBounds + tempXBounds, d + yBounds + tempYBounds, z));
					}
					numDoors++;
				}


				if (!tempTile)
				{
					slog("Failed to make a floor tile of some kind!");
					return NULL;
				}


				yBounds += tempTile->bounds.h;  //From spawn, controls the horizontal tiles
				//gfc_list_append(level->floorPlan, tempTile);

			}
			//slog("---------------------------------------------------------");




			xBounds += tempTile->bounds.w;
			yBounds = tempTile->bounds.h;


		}
		//slog("-------------------------------------------------------------------------------------------");
	}

	return NULL;
	
}

//Also pushes back TILES! DO NOT FORGET AGAIN!
void levelPosCheck(Level* level, Entity* self)
{
	if (!level)
	{
		slog("Illegal Level!");
		return;
	}

	if (self->position.x < level->bounds.x)
	{
		//Player is out of bounds on the min X
		//Set player's pos to the bounds.x
		self->position.x = level->bounds.x;
	}

	if (self->position.y < level->bounds.y)
	{
		self->position.y = level->bounds.y;
	}

	if (self->position.z < level->bounds.z)
	{
		self->position.z = level->bounds.z;
	}

	if (self->position.x > level->bounds.x + level->bounds.w)
	{
		self->position.x = level->bounds.x + level->bounds.w;
	}

	if (self->position.y > level->bounds.y + level->bounds.h)
	{
		self->position.y = level->bounds.y + level->bounds.h;
	}

	if (self->position.z > level->bounds.z + level->bounds.d)
	{
		self->position.z = level->bounds.z + level->bounds.d;
	}
}

/*
	Check if the bounding box provided is clipping or outside the level bounds
	Recieves the level to compare and the bounding box in world space
	Returns ENUMS 0-6 to tell you which axis and either min or max is out of bounds
	Returns -1 if the level is illegal!
	
*/
Uint8 levelBoundsCheck(Level* level, GFC_Box aabb)
{
	if (!level)
	{
		slog("Cannot bounds check illegal level");
		return -1;
	}

	if (aabb.x < level->bounds.x)
	{
		return LB_MIN_X;
	}

	if (aabb.y < level->bounds.y)
	{
		return LB_MIN_Y;
	}

	if (aabb.z < level->bounds.z)
	{
		return LB_MIN_Z;
	}

	if (aabb.x + aabb.w > level->bounds.x + level->bounds.w)
	{
		return LB_MAX_X;
	}

	if (aabb.y + aabb.h > level->bounds.y + level->bounds.h)
	{
		return LB_MAX_Y;
	}

	if (aabb.z + aabb.d > level->bounds.z + level->bounds.d)
	{
		return LB_MAX_Z;
	}



	return LB_NO_TOUCH;
}

void setLevel(Level* inLevel)
{
	theLevel = inLevel;
}


Uint32 levelGetTileIndex(Level* level, Uint16 x, Uint16 y)
{
	if (!level)
	{
		return -1;
	}

	//return y * level->tileSize.x
}

void killLevel(Level* level)
{
	//gfc_list_clear(level);
	entityKillAll();
}

Level* mainMenu()
{
	Level* level;
	Entity* tempTile;
	Entity* player;
	Uint16 xBounds, yBounds = 0;
	Entity* temp;

	level = levelNew();

	if (!level)
	{
		slog("Failed to create the main menu level!");
		return NULL;
	}

	player = getPlayer();

	if (!player)
	{
		slog("Failed to get the player when loading new level!");
		return NULL;
	}

	player->position = gfc_vector3d(20,20,10);

	tempTile = tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(0, 0, 0));;
	tempTile->_inUse = 0;
	xBounds = tempTile->bounds.w;
	yBounds = tempTile->bounds.h;

	makeRoom(level, 10, xBounds, yBounds, 0, D_NONE);

	

	level->sunPos = gfc_vector3d(0, 0, 40);
	level->ambientColor = gfc_vector4d(1, 1, 1, 0.75);

	temp = glassEntityNew(0.4f,1.0f,1.0f,gfc_vector3d(40,40,10));
	temp = glassEntityNew(0.4f, 0.2f, 1.0f, gfc_vector3d(40, 60, 10));

	//temp = enemyEntityNew(gfc_vector3d(40, 40, 10), ROLE_FLY_SNIP);
	
	temp = enemyEntityNew(gfc_vector3d(60, 40, 15), ROLE_TEST_ENEMY);

	//Load the button + Menu UI stuff
	//temp = enemyEntityNew(gfc_vector3d(20, 20, 10), ROLE_FLY_SNIP);
}

Level* viewDungeon()
{
	Level* level;
	Entity* player;
	Entity* tempTile;
	Uint16 xBounds, yBounds = 0;
	Entity* temp;

	Uint8 count = 0;

	int cx = 0, cy = 0; //Current position of where I am walking
	int lx = 0, ly = 0; //Last position I was at
	Uint32 cDepth = 0;

	GFC_List* rooms = gfc_list_new();
	Room* room;
	Uint8 walkDir = 0; //The direction I starting walking on this snake!
	Uint8 lastDir = 0; //Last Direction I drunk walked
	Uint8 rnum = 0;  //Current Direction to drunk walk
	Uint8 lastDirDiag = 0;
	Uint8 end = 0;

	level = levelNew();

	if (!level)
	{
		slog("Failed to create the main menu level!");
		return NULL;
	}

	player = getPlayer();

	if (!player)
	{
		slog("Failed to get the player when loading new level!");
		return NULL;
	}

	player->position = gfc_vector3d(40, 40, 10);

	tempTile = tempTile = tileEntityNew(TT_FLOOR, gfc_vector3d(0, 0, 0));;
	tempTile->_inUse = 0;
	xBounds = tempTile->bounds.w;
	yBounds = tempTile->bounds.h;

	makeRoom(level, roomSizeDungeon, xBounds, yBounds, depthDungeon, D_NONE);

	//temp = enemyEntityNew(gfc_vector3d(20, 20, 10), ROLE_FLY_SNIP);

	level->sunPos = gfc_vector3d(0, 0, 40);
	level->ambientColor = gfc_vector4d(40, 40, 10, 0.75);

	while (!end)
	{
		//1,3,5, or 7

		if (!lastDir)
		{
			//If this is my first step, I can never walk to a D_NONE!
			rnum = rand() % 4;
			//walkDir = rnum;
		}
		else
		{
			rnum = rand() % 4;

			/*
			while (rnum == lastDir)
			{
				rnum = rand() % 4;
			}
			*/
		}
		lx = cx;
		ly = cy;

		switch (rnum)
		{
		case 1:
			rnum = D_NORTH;
			cx++;
			break;

		case 2:
			rnum = D_EAST;
			cy--;
			break;

		case 3:
			rnum = D_SOUTH;;
			cx--;
			break;

		default:
			rnum = D_WEST;
			cy++;
			break;
		}

		if (abs(cx) >= depthDungeon || abs(cy) >= depthDungeon)
		{
			slog("We have gone far enough!");
			slog("CX: %d CY: %d", cx, cy);
			//This where I need to reset to 0,0 and choose a new 'door' to walk through
			end = 1;
		}


		room = malloc(sizeof(Room));

		if (!room)
		{
			slog("Failed to make door!");
			gfc_list_delete(rooms);
			return;
		}

		room->x = cx;
		room->y = cy;

		//slog("CX: %d CY: %d", cx, cy);
		//slog("rnum: %d", rnum);
		//slog("Last Dir: %d", lastDir);
		//slog("Depth: %d\n\n", cDepth);

		if (validateRooms(rooms, room))
		{
			//Make door
			//Keep walking then 
			// pick a direction that is not the same as the way we just were walking
			gfc_list_append(rooms, room);


			//Need to check if the room should be spawned diagonolly!
			if (!lastDirDiag && cx != 0 && cy != 0)
			{
				//It is diagonal
				//Need to figure out in what direction
				cDepth = max(abs(cx), abs(cy));//abs(cx) + abs(cy); //max(cx, cy); //max(abs(cx), abs(cy));

				if (cDepth == 0)
				{
					slog("We have a diagonal issue!");
					end = 1;
				}
				else
				{
					room->depth = cDepth;
					lastDirDiag = 1;
				}



				if (cx > 0)
				{
					//North

					if (cy > 0)
					{
						//North West
						makeRoom(level, roomSizeDungeon, xBounds, yBounds, cDepth, D_NORTHWEST);
					}
					else
					{
						//North East
						makeRoom(level, roomSizeDungeon, xBounds, yBounds, cDepth, D_NORTHEAST);
					}
				}
				else
				{
					//South

					if (cy > 0)
					{
						//South West
						makeRoom(level, roomSizeDungeon, xBounds, yBounds, cDepth, D_SOUTHWEST);
					}
					else
					{
						//South East
						makeRoom(level, roomSizeDungeon, xBounds, yBounds, cDepth, D_SOUTHEAST);
					}
				}
			}
			else
			{
				//It is horizontal/vertical, dir does not change
				cDepth = abs(cx) + abs(cy);

				if (cDepth == 0)
				{
					slog("We have an issue! Ending walk!");
					slog("cx: %d cy: %d", cx, cy);
					end = 1;
				}
				else
				{
					room->depth = cDepth;
					lastDirDiag = 0;

					makeRoom(level, roomSizeDungeon, xBounds, yBounds, cDepth, rnum);
				}

			}


			lastDir = rnum;
		}
		else
		{
			//We are done walking because we stepped on ourself or hit max depth
			slog("WE HIT THE END CONDITION FOR THE DRUNK WALK!");
			end = 1;
		}




		//makeRoom(level, roomSize, xBounds, yBounds, cDepth, rnum);

		if (end == 1)
		{
			count++;
			if (count < 4)
			{
				end = 0;
				cx = 0;
				cy = 0;
				cDepth = 0;
			}
			else
			{

			}

		}
	};

	//level->floorPlan = rooms;
	return level;
}


GFC_Vector3D getLevelSunPos()
{
	if (!theLevel)
	{
		slog("No level!");
		return gfc_vector3d(0, 0, 0);
	}
	
	return theLevel->sunPos;
}

GFC_Vector4D getLevelAmbientColor()
{
	if (!theLevel)
	{
		slog("No level!");
		return gfc_vector4d(1, 1, 1, 0.25);
	}
	return theLevel->ambientColor;
}

/*
	These functions;
	Adjusts the parameters of the viewDungeon function
	DOES NOT DESTROY NOR REMAKE THE LEVEL!
*/
void customDepthChange(Uint8 isAdd)
{

	if (isAdd)
	{
		if (depthDungeon == UINT8_MAX)
		{
			slog("Depth overflow! Cannot add!");
			return;
		}
		else
		{
			depthDungeon++;
			return;
		}
	}
	else
	{
		if (depthDungeon <= 3)
		{
			slog("Depth underflow! Cannot subtract!");
			return;
		}
		else
		{
			depthDungeon--;
			return;
		}
	}

	
	
}
void customDungeonRoomSize(Uint8 isAdd)
{

	if (isAdd)
	{
		if (roomSizeDungeon == UINT8_MAX)
		{
			slog("Depth overflow! Cannot add!");
			return;
		}
		else
		{
			roomSizeDungeon++;
			return;
		}
	}
	else
	{
		if (roomSizeDungeon <= 3)
		{
			slog("Depth underflow! Cannot subtract!");
			return;
		}
		else
		{
			roomSizeDungeon--;
			return;
		}
	}



}

void customDungeonSpawners()
{
	if (canSpawners)
	{
		canSpawners = 0;
	}
	else
	{
		canSpawners = 1;
	}
}

void customDungeonFreeze()
{
	if (canFreeze)
	{
		canFreeze = 0;
	}
	else
	{
		canFreeze = 1;
	}
}

void customDungeonGravity()
{
	if (canGravity)
	{
		canGravity = 0;
	}
	else
	{
		canGravity = 1;
	}
}

void customDungeonFling()
{
	if (canFling)
	{
		canFling = 0;
	}
	else
	{
		canFling = 1;
	}
}

void customDungeonQuake()
{
	if (canQuake)
	{
		canQuake = 0;
	}
	else
	{
		canQuake = 1;
	}
}

void saveLevelToJson(Level* level)
{
	SJson* json = NULL;
	SJson* ljson = NULL;
	SJson* entitiesArray = NULL;
	SJson* uiArray = NULL;
	SJson* temp = NULL;

	GFC_List* entityData = {0};

	Uint32 count,c = 0;
	int posX, posY, posZ = 0;  //The entities can be in negative world space!
	
	const char* role = NULL;
	const char* team = NULL;

	Entity* dude = NULL;

	if (!level)
	{
		slog("No level to save!");
		return;
	}

	json = sj_object_new();

	if (!json)
	{
		slog("Failed to create JSON to save level!");
		return;
	}

	ljson = sj_object_new();

	if(!ljson)
	{
		slog("Failed to make level part of JSON!");
		sj_free(json);
		return;
	}

	entitiesArray = sj_array_new();

	if (!entitiesArray)
	{
		slog("Failed to make entity JSON array!");

		goto fail;
	}

	sj_object_insert(ljson, "name", sj_new_str("New Custom Level!"));
	

	
	entityData = gfc_list_new();

	if (!entityData)
	{
		slog("Failed to get Entity Data!");
		goto fail;
	}

	getEntityData(entityData);

	count = gfc_list_get_count(entityData);

	for (c = 0; c < count; c++)
	{
		dude = gfc_list_get_nth(entityData, c);

		if (!dude)
		{
			slog("Failed to get entity from Entity Array!");

		}

		temp = sj_object_new();

		if (!temp)
		{
			slog("Failed to make json inside entity data loop!");
			goto fail;
		}

		posX = dude->position.x;
		posY = dude->position.y;
		posZ = dude->position.z;


		sj_object_insert(temp, "positionX", sj_new_int(posX));
		sj_object_insert(temp, "positionY", sj_new_int(posY));
		sj_object_insert(temp, "positionZ", sj_new_int(posZ));

		if (!dude->name)
		{
			sj_object_insert(temp, "name", sj_new_str("No Name"));
		}
		else
		{
			sj_object_insert(temp, "name", sj_new_str(dude->name));
		}


		switch (dude->role)
		{
			case ROLE_FLOOR:

			case ROLE_FLOOR_TRAP:

				//Do work to figure out which floor role you are. For now where I do not have walls or doors with special features over the default floor,
				//It does not really matter, they just lose their color
				
				role = "ROLE_FLOOR";

			default:
				role = getRoleFromInt(dude->role);
		}

		sj_object_insert(temp, "role", sj_new_str(role));
		
		sj_array_append(entitiesArray, temp);
	}

	sj_object_insert(ljson, "entities", entitiesArray);
	sj_object_insert(json, "level", ljson);
	slog("Trying to save JSON!");

	sj_save(json, "levels/New_Custom_Level.level");



	if (json)
	{
		sj_free(json);
	}
		
	if (entitiesArray)
	{
		gfc_list_delete(entityData);
	}

	slog("Successfully saved the JSON Level!");
	return;

fail:
	slog("Failed to save the level!");


	if (json)
		sj_free(json);

	if (entityData)
	{
		gfc_list_delete(entityData);
	}

	if (temp)
	{
		sj_free(temp);
	}

	return;
}