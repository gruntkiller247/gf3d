


#include "simple_logger.h"
#include "simple_json.h"
#include "gfc_color.h"
#include "gfc_matrix.h"
#include "gfc_audio.h"
#include "entity.h"
#include "model.h"
#include "enemy.h"

typedef struct
{
	Entity* entityList;
	Uint32 maxEnts;


}EntityManager;

static EntityManager entityManager = { 0 };
static Uint32 id = 0;

static Mix_Chunk* quake1 = NULL;
static Mix_Chunk* quake2 = NULL;
static Mix_Chunk* quake3 = NULL;

void entityClose();
void entityFree(Entity* thing);


void entityInit(Uint32 maxEnts)
{
	if (!maxEnts)
	{
		slog("Failed to initalize entiy system");
		return;
	}

	if (entityManager.maxEnts != 0)
	{
		slog("Cannot make a second entity manager!");
		return;
	}



	quake1 = Mix_LoadWAV("audio/Remember Quake - 1.mp3");
	quake2 = Mix_LoadWAV("audio/Remember Quake - 2.mp3");
	quake3 = Mix_LoadWAV("audio/Remember Quake - 3.mp3");

	if (!quake1)
	{
		slog("Failed to load quake sound 1: %s", Mix_GetError());
		return;
	}

	if (!quake2)
	{
		slog("Failed to load quake sound 1: %s", Mix_GetError());
		
		Mix_FreeChunk(quake1);
		
		return;
	}

	if (!quake3)
	{
		slog("Failed to load quake sound 1: %s", Mix_GetError());

		Mix_FreeChunk(quake2);
		Mix_FreeChunk(quake3);

		return;
	}

	entityManager.entityList = gfc_allocate_array(sizeof(Entity), maxEnts);

	if (!entityManager.entityList)
	{
		slog("Failed to create entity list for %i entities!", maxEnts);
		return;
	}
	entityManager.maxEnts = maxEnts;

	slog("Entity System initalized!");
	atexit(entityClose);
	
}



Entity* entityNew()
{
	int c;

	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (entityManager.entityList[c]._inUse)
			continue;

		entityManager.entityList[c]._inUse = 1;
		entityManager.entityList[c].id = id;
		
		id++;

		entityManager.entityList[c].scale = gfc_vector3d(1,1,1);
		entityManager.entityList[c].color = GFC_COLOR_WHITE;

		entityManager.entityList[c].maxFreeze = SE_FREEZE_TIME;
		entityManager.entityList[c].damage = 1;
		entityManager.entityList[c].ignoreGravity = 0;
		entityManager.entityList[c].reverseGravity = 0;
		entityManager.entityList[c].reverseGravityMax = SE_GRAVITY_TIME;
		entityManager.entityList[c].quake = 0;
		entityManager.entityList[c].flinged = 0;
		entityManager.entityList[c].sound = NULL;

		//entityManager.entityList[c].model = "models/dino/dino.json"; //"models/floor/floor.json";
		//entityManager.entityList[c].directionLooking = 0;

		//slog("ID: %i", id);

		return &entityManager.entityList[c];
	}

	return NULL;
}

void entityUpdate(Entity* self)
{
	Uint8 bounds;
	Level* level;
	Entity* quakeCube;
	GFC_Vector3D temp = { 0 };
	Uint8 direction;
	Uint8 rd;

	if (!self)
	{
		slog("Cannot update NULL entity!");
		return;
	}
	
	//slog("ID: %i", self->id);

	level = getLevel();

	if (!level)
	{
		slog("Failed to get the level in Entity Update!");
		return;
	}

	if (self->role == ROLE_PLAYER)
	{
		if (self->quake == 1)
		{
			//Spawn the Quake cube in fron of the enemy's POV!
			//slog("QUAKE!");
			self->hp++;
			
			rd = (int) rand() % 3;
			
			switch (rd)
			{
				
				case 0:
					Mix_PlayChannel(3, quake1, 0);
					break;

				case 1:
					Mix_PlayChannel(3, quake2, 0);
					break;

				case 2:
					Mix_PlayChannel(3, quake3, 0);
					break;

				default:

					slog("Failed to find the Quak Sound!");

					break;

			}

			
			//quakeCube = enemyEntityNew(self->position, ROLE_QUAKE_ENEMY);
			self->quake = 0;
		}
		
	}

	//slog("I am bozo! my ignore gravity is: %d", self->ignoreGravity);
	
	if (!self->ignoreGravity)
	{
		if (!self->reverseGravity)
		{
			self->position.z -= 0.3f;
		}
		else
		{
			//slog("Revrse gravity!");
			self->reverseGravityTimer++;
			self->position.z += 0.3f;
		}

		if (self->reverseGravityTimer >= self->reverseGravityMax)
		{
			self->reverseGravity = 0;
			self->reverseGravityTimer = 0;
		}
		
	}

	if (self->isFrozen)
	{
		//slog("I AM FUCKING COLD!\n%i\n%i",self->frozenTimer,self->maxFreeze);
		self->frozenTimer++;
	}

	if (self->frozenTimer >= self->maxFreeze)
	{
		//slog("I AM WARM AGAIN!");
		self->frozenTimer = 0;
		self->isFrozen = 0;
	}

	if (self->update)
	{
		self->update(self);
	}
	

	//Temp disabling while I am testing the level generator! - ME
	levelPosCheck(level, self);

	/*
	bounds = levelBoundsCheck(getLevel(), self->bounds);

	//slog("Bounds: %i", bounds);

	switch (bounds)
	{
		case LB_NO_TOUCH:
			
		break;

		case LB_MIN_X:

			self->position.x = level->bounds.x;

			break;

		case LB_MAX_X:

			self->position.x = level->bounds.x + level->bounds.w;
			break;

		case LB_MIN_Y:

			self->position.y = level->bounds.y;

			break;

		case LB_MAX_Y:

			self->position.y = level->bounds.y + level->bounds.h;
			break;

		case LB_MIN_Z:

			self->position.z = level->bounds.z;

			break;

		case LB_MAX_Z:

			self->position.z = level->bounds.z + level->bounds.d;
			
			break;

		default:

			slog("Bogus data from levelBoundsCheck!");
			break;
	}
	



	//Put everything involving movement here!

	//if (!entityMoveCheck(self, self->velocity))
	{
		//gfc_vector3d_add(self->position, self->velocity);
	}
	*/

}


void entityUpdateAll()
{
	int c;
	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (entityManager.entityList[c]._inUse)
			entityUpdate(&entityManager.entityList[c]);
	}
}

void entityThink(Entity* self)
{
	if (!self)
	{
		slog("Cannot think for a NULL entity!");
		return;
	}

	if (self->think)
	{
		self->think(self);
	}
}


void entityThinkAll()
{
	int c;
	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (entityManager.entityList[c]._inUse)
			entityThink(&entityManager.entityList[c]);
	}
}

void entityTouch(Entity* self, Entity* toucher)
{
	if (!self || !toucher)
	{
		return;
	}

	//slog("\nself: %i\ntoucher: %i",self->role,toucher->role);
	
	if (self->touch)
	{
		self->touch(self, toucher);
	}
	else
	{
		//slog("Entity has no touch!");
	}

		
	if (toucher->touch)
	{
		toucher->touch(toucher, self);
	}
	else
	{
		//slog("Entity has no touch!");
	}
	

}

void entityTouchAll()
{
	int c,d;
	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (!entityManager.entityList[c]._inUse)
			continue;

		if (entityManager.entityList[c].team == TEAM_IGNORE)
		{
			//slog("IGNORED! - C %i", entityManager.entityList[0].team);
			continue;
		}

		
		for (d = c + 1; d < entityManager.maxEnts; d++)
		{
			if (!entityManager.entityList[d]._inUse)
				continue;


			if (entityManager.entityList[d].team == TEAM_IGNORE)
			{
				//slog("IGNORED! - D %i", entityManager.entityList[d].team);
				continue;
			}
			
			
			if (entityManager.entityList[d].team == entityManager.entityList[c].team)
				continue;
			

			

			entityTouch(&entityManager.entityList[c], &entityManager.entityList[d]);
		}
		
		
	}
}

void entityDraw(Entity* self)
{
	int c;

	if (!self || !self->_inUse)
	{
		slog("Cannot draw null/not in use entity!");
		return;
	}

	if (self->draw)
	{
		//slog("I am drawing myself!");
		self->draw(self);
		
	}
	else
	{
		gfc_matrix4_from_vectors(self->mat, self->position, self->rotation, self->scale);

		gf3d_model_queue_render(self->model, self->mat, self->color);
	}

	//slog("I am being drawn and my name is %s",self->name);
	

}

void entityDrawAll()
{
	int c;

	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (!entityManager.entityList[c]._inUse)
			continue;

		entityDraw(&entityManager.entityList[c]);
	}
}


void entityFree(Entity* self)
{
	if (!self)
	{
		slog("Cannot free null entity!");
		return;
	}

	if (!self->_inUse)
	{
		return;
	}

	if (self->free)
	{
		//slog("Freeing entity id: %d", self->id);
		self->free(self);
		
	}

	model_free(self->model);

	if (self->model2)
	{
		model_free(self->model2);
	}

	memset(self, 0, sizeof(Entity));
	//free(self);
}

void entityFreeAll()
{
	int c;
	for (c = 0; c < entityManager.maxEnts; c++)
	{

		if (entityManager.entityList[c]._inUse || entityManager.entityList[c]._inUse == NULL)
			continue;


		entityFree(&entityManager.entityList[c]);

	}
}


void entityClose()
{
	int c;

	if (!entityManager.entityList)
	{
		slog("Trying to free enetityManger without an entityList!");
		return;
	}

	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (entityManager.entityList[c]._inUse)
			entityFree(&entityManager.entityList[c]);
		
		
	}

	Mix_FreeChunk(quake1);
	Mix_FreeChunk(quake2);
	Mix_FreeChunk(quake3);

	free(entityManager.entityList);
	memset(&entityManager, 0, sizeof(EntityManager));
	slog("Entity System Closed!");
}

/*
	Kills every entity without closing the manager!
	Used when changing levels!
*/
void entityKillAll()
{
	int c;
	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (thePlayer && thePlayer == &entityManager.entityList[c])
			continue;

		if (theCamera && theCamera == &entityManager.entityList[c])
			continue;

		entityFree(&entityManager.entityList[c]);
		
	}
}

void setPlayer(Entity* newPlayer)
{
	thePlayer = newPlayer;
}

Entity* getPlayer()
{
	return thePlayer;
}

void setCamera(Entity* newCam)
{
	theCamera = newCam;
}


Entity* getCamera()
{
	return theCamera;
}

Uint8 isPlayerDead()
{
	Entity* player = getPlayer();
	
	if (!player)
	{
		slog("No player!");
		return 0;
	}

	if (player->hp <= 0)
	{
		return 1;
	}

	return 0;
}

Uint8 setPlayerDead();

void resetPlayer()
{
	Entity* player = getPlayer();

	if (!player)
	{
		slog("No player!");
		return;
	}

	player->hp = player->maxHp;
	//Anyone other reset stuff here!
}

void killPlayer()
{
	Entity* player = getPlayer();

	if (!player)
	{
		slog("No player!");
		return;
	}

	player->hp = (Uint8)0;
}

void entityThinkUpdatePlayer()
{
	if (!thePlayer)
	{
		slog("No player to think and update!");
		return;
	}

	if (!theCamera)
	{
		slog("No camera to think and update!");
		return;
	}

	if (theCamera->think)
	{
		theCamera->think(theCamera);
	}

	if (thePlayer->think)
	{
		thePlayer->think(thePlayer);
	}

	if (!theCamera->reverseGravity)
	{
		theCamera->position.z -= 0.3f;
	}


	if (!thePlayer->reverseGravity)
	{
		thePlayer->position.z -= 0.3f;
	}

	if (theCamera->update)
	{
		theCamera->update(theCamera);
	}

	if (thePlayer->update)
	{
		thePlayer->update(thePlayer);
	}
}


//IDK if I need this
GFC_Vector3D deltaVelocity(Entity* self)
{
	if (!self)
		return;

	//return gfc_vector3d_new();
}


void getEntityData(GFC_List* list)
{
	if (!list)
	{
		slog("No list to store entity data!");
		return;
	}

	int c;
	for (c = 0; c < entityManager.maxEnts; c++)
	{
		if (!entityManager.entityList[c]._inUse)
			continue;

		gfc_list_append(list, &entityManager.entityList[c]);

	}
}

const char* getRoleFromInt(Uint32 role)
{
	//slog("\n\n\n\nRole: %d \n\n\n\n", role);
	switch(role)
	{
		case ROLE_PLAYER:

			return "ROLE_PLAYER";

		case ROLE_WALL:

			return "ROLE_WALL";

		case ROLE_FLOOR:

			return "ROLE_FLOOR";

		case ROLE_FLOOR_TRAP:

			return "ROLE_FLOOR_TRAP";

		case ROLE_TRASH:

			return "ROLE_TRASH";

		case ROLE_STATION:

			return "ROLE_STATION";

		case ROLE_MOTHER:

			return "ROLE_MOTHER";

		case ROLE_FLY_SNIP:

			return "ROLE_FLY_SNIP";

		case TT_EMPTY:

			return "TT_EMPTY";


		case TT_FLOOR:
			return "TT_FLOOR";
	
		case TT_DOOR:
			return "TT_DOOR";
				
		case TT_SABER:
			return "TT_SABER";
				
		case TT_WALL:
			return "TT_WALL";

		case TT_FREEZE:
			return "TT_FREEZE";

		case TT_ENEMY_SPAWNER:
			return "TT_ENEMY_SPAWNER";

		case TT_GRAVITY:
			return "TT_GRAVITY";
				
		case TT_QUAKE:
			return "TT_QUAKE";

		case TT_FLING:
			return "TT_FLING";

		default:
			slog("getRoleFromInt does not know what this is !");
			return "ROLE_NONE";
	}
		
}



