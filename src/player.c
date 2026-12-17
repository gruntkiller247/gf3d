#include "simple_logger.h"

#include "gfc_vector.h"
#include "gfc_input.h"
#include "gfc_matrix.h"
#include "gf3d_vgraphics.h"

#include "player.h"
#include "entity.h"
#include "model.h"
#include "level.h"
#include "camera.h"
#include "projectile.h"
#include "bomb.h"
#include "tile.h"

static Level* theLevel = NULL;
//Setup gets + setters!





void playerFree(Entity* self);
void playerTouch(Entity* self, Entity* toucher);
void playerDraw(Entity* self);
GFC_Vector3D getForward(Entity* self);

Entity* playerEntityNew(GFC_Vector3D position)
{
	Entity* self;
	Entity* camera;
	PlayerData* data;

	if (thePlayer)
		return thePlayer;

	self = entityNew();

	if (!self)
	{	
		slog("Failed to make the player");
		return NULL;
	}

	self->model = model_load("models/dino/dino.json");
	self->position = position;
	self->think = playerThink;
	self->update = playerUpdate;

	self->data = malloc(sizeof(PlayerData));
	self->free = playerFree;
	self->touch = playerTouch;
	self->draw = playerDraw;
	self->team = TEAM_PLAYER;
	self->role = ROLE_PLAYER;
	self->velocityLastFrame = gfc_vector3d(0,0,0);

	self->damage = 0;
	self->maxHp = 3;
	self->hp = self->maxHp;

	self->quake = 0;
	

	//GFC Box has a bounds. x,y,z w,h,d
	//x,y,z are the minimum positions of the box
	//w,h,d are the routes to the max pos
	//maxX,maxY,maxZ = x+w, y+h, z+d

	self->bounds = self->model->mesh->bounds;

	data = (PlayerData*)self->data;

	if (!data)
	{
		slog("Failed to make Player Data!");
		return NULL;
	}


	//Camera needs to think after the player!
	data->camera = cameraEntityNew();
	data->canAttack = 1;

	if (!data->camera)
	{
		slog("Failed to make the player's camera!");
		return NULL;
	}
	
	/*
	data->camera->position.x = self->position.x;
	data->camera->position.y = self->position.y;
	data->camera->position.z = self->position.z;
	*/

	data->playerRotation.x = 0;
	data->playerRotation.y = GFC_PI / 6;
	data->panSpeed = 0.05f;
	
	setPlayer(self);
	strcpy(self->name, "Player!");
	
	return self;
}

void playerFree(Entity* self)
{
	if (!self || !self->data)
	{
		slog("Cannot free NULL player!");
		return;
	}
	PlayerData *data = (PlayerData*)self->data;

	free(data);
	self->data = NULL;
}

void playerThink(Entity* self)
{
	GFC_Vector3D move = { 0 };
	GFC_Vector3D floor;
	GFC_Vector3D offsetEdge;
	GFC_Edge3D edge;
	PlayerData* data;
	Entity* camera;
	CameraData* cData;
	Uint8 direction;

	if (!self || !self->data)
	{
		slog("Player does not exist!");
		return NULL;
	}

	data = (PlayerData*)self->data;
	

	if (!data)
	{
		slog("Player does not have their data!");
		return;
	}

	//slog("Player: %d" + self->ignoreGravity);
	//slog("I AM DOING IT! I AM THINKING!");

	camera = getCamera();

	if (!camera)
	{
		slog("The Player could not find the camera!");
		return;
	}

	cData = (CameraData*)camera->data;

	if (!cData)
	{
		slog("Player failed to find the camera's data!");
		return;
	}


	if (gfc_input_command_down("panleft"))
	{
		if (data->playerRotation.x + data->panSpeed >= 2* GFC_PI)
		{
			//Player is doing the hookie pookie and turning around!
			data->playerRotation.x = 0;
		}
		else
		{
			//Player is mid hookie pookie!
			data->playerRotation.x += data->panSpeed;
		}
		
	}

	if (gfc_input_command_down("panright"))
	{
		if (data->playerRotation.x - data->panSpeed <= 0)
		{
			//Player is doing the hookie pookie and turning around!
			data->playerRotation.x = 2* GFC_PI;
		}
		else
		{
			//Player is mid hookie pookie!
			data->playerRotation.x -= data->panSpeed;
		}
	}

	if (gfc_input_command_down("pandown"))
	{
		if (data->playerRotation.y + data->panSpeed >= GFC_PI / 2)
		{
			//Do not let happen
		}
		else
		{
			data->playerRotation.y += data->panSpeed;
		}
		
	}

	if (gfc_input_command_down("panup"))
	{
		if (data->playerRotation.y - data->panSpeed <= -1*(GFC_PI / 2))
		{
			//Do not let happen
		}
		else
		{
			data->playerRotation.y -= data->panSpeed;
		}
		
	}

	//slog("\nPlayerRotation x: %f\nPlayerRotation y: %f", data->playerRotation.x, data->playerRotation.y);
	
	//Player Movement
	if (gfc_input_command_down("item_up"))
	{
		move.y = 1;
	}

	if (gfc_input_command_down("item_down"))
	{
		move.y = -1;
	}

	if (gfc_input_command_down("item_left"))
	{
		move.x = -1;
	}

	if (gfc_input_command_down("item_right"))
	{
		move.x = 1;
	}

	if (gfc_input_key_pressed("SPACE"))
	{
		move.z = 1;
	}
	else
	{
		move.z = 0;
	}

	//Player only state!
	if (self->flinged == 1)
	{
		direction = rand() % 8;
		slog("Flinging player!");

		//Fling the player?
		switch (direction)
		{
		case(D_NORTH):

			//slog("Moving North!");
			move.x += 1;

			break;

		case(D_NORTHEAST):
			move.x += 1;
			move.y += 1;

			//slog("Moving North East!");
			break;

		case(D_EAST):
			move.y += 1;

			//slog("Moving East!");
			break;

		case(D_SOUTHEAST):
			move.x += -1;
			move.y += 1;

			//slog("Moving South East!");
			break;

		case(D_SOUTH):
			move.x += -1;
			//slog("Moving South");
			break;

		case(D_SOUTHWEST):
			move.x += -1;
			move.y += -1;

			//slog("Moving South West!");
			break;

		case(D_WEST):
			move.y += -1;

			//slog("Moving West!");
			break;

		case(D_NORTHWEST):
			move.x += 1;
			move.y += -1;

			//slog("Moving North West!");
			break;

		default:

			slog("No real direction given for monster movement!");
			return;
		}

		move.x *= SE_FLING_SPEED;
		move.y *= SE_FLING_SPEED;
		move.z += 1.0 / SE_FLING_SPEED;

		self->velocity.x += move.x;
		self->velocity.y += move.y;
		self->flinged = 0;

	}


	if (move.z)
	{
		if (move.z > 0)
		{
			//Check is grounded here - TODO
			self->position.z+= PLAYER_JUMP_HEIGHT;
		}
		else
		{
			//self->position.z--;
		}
	}
	

	GFC_Vector3D offset = gfc_vector3d(0, 0, 100);

	//Player Movement Update - Done in Think, yeah I know!
	if ((move.x) || (move.y))
	{
		if (!self->isFrozen)
		{
			gfc_vector3d_normalize(&move);

			gfc_vector3d_rotate_about_z(&move, data->playerRotation.x);
			
			//self->velocityLastFrame = self->velocityLastFrame;
			self->velocity = move;
		}

		
	}

	gfc_vector3d_add(self->position, self->position, self->velocity);

	gfc_vector3d_scale(offset, offset, cData->cameraFollowDistance);
	gfc_vector3d_rotate_about_z(&offset, data->playerRotation.x);

	self->rotation.z = data->playerRotation.x;

	gfc_vector3d_rotate_about_x(&offset, data->playerRotation.y);
	self->rotation.y = data->playerRotation.y;

	if (gfc_vector3d_magnitude_squared(self->velocity) > 0.1)
	{
		gfc_vector3d_scale(self->velocity, self->velocity, 0.8);
	}
	else
	{
		//slog("Clearing!");
		gfc_vector3d_clear(self->velocity);
	}
	//slog("Player's current velocity: %f,%f,%f\nPlayer's last frame velocity: %f,%f,%f", self->velocity.x, self->velocity.y, self->velocity.z, self->velocityLastFrame.x, self->velocityLastFrame.y, self->velocityLastFrame.z);

	//slog("\nPlayer's spacial position x: %f\nPlayer's spacial position y: %f",self->position.x,self->position.y);
}

void playerUpdate(Entity* self)
{
	PlayerData* data;
	Entity* proj;
	GFC_Vector3D temp;
	
	if (!self)
	{
		slog("Player does not exist in update!");
		return NULL;
	}
	
	data = (PlayerData*)self->data;


	if (!data)
	{
		slog("Player does not have their data!");
		return;
	}

	if (data->canAttack)
	{
		if (gfc_input_key_pressed("f"))
		{
			//Shooting a 'gun'
			//slog("Shooting test proj!");
			proj = projectileEntityNew(self->position, self->team, TTL_PROJ_DEFAULT, ROLE_DEFAULT_PROJ);

			if (proj)
			{
				projectileGiveMove(proj, getForward(self));
			}
		}
		else if (gfc_input_key_pressed("v"))
		{
			temp = getForward(self);
			gfc_vector3d_add(temp, temp, self->position);
			proj = projectileEntityNew(temp, self->team, TTL_PROJ_MELEE, ROLE_DEFAULT_PROJ);

		}
		else if (gfc_input_key_pressed("g"))
		{
			proj = bombEntityNew(self->position, self->team, TTL_BOMB_DEFAULT, ROLE_DEFAULT_BOMB);
		}
		else if (gfc_input_key_pressed("b"))
		{
			proj = bombEntityNew(self->position, self->team, TTL_BOMB_LAVA, ROLE_LAVA_BOMB);
		}
		else if (gfc_input_key_pressed("e"))
		{
			//Freezing shot, no dmg!
			proj = projectileEntityNew(self->position, self->team, TTL_PROJ_DEFAULT, ROLE_FREEZE_PROJ);

			if (proj)
			{
				projectileGiveMove(proj, getForward(self));
			}
		}
		else
		{

		}
	}
	

	GFC_Vector3D offset = { 0,0,0 };

	//Add keys to spawn each enemy type!
	if (gfc_input_key_pressed("1"))
	{
		enemyEntityNew(offset, ROLE_MOTHER);
	}
	else if (gfc_input_key_pressed("2"))
	{
		enemyEntityNew(offset, ROLE_TRASH);
	}
	else if (gfc_input_key_pressed("3"))
	{
		enemyEntityNew(offset, ROLE_SUICIDER);
	}
	else if (gfc_input_key_pressed("4"))
	{
		enemyEntityNew(offset, ROLE_STATION);
	}
	else if (gfc_input_key_pressed("5"))
	{
		enemyEntityNew(offset, ROLE_FLY_SNIP);
	}
	else if (gfc_input_key_pressed("6"))
	{
		//tileEntityNew(TT_ENEMY_SPAWNER,gfc_vector3d(self->position.x,self->position.y,3));
	}
	else
	{

	}
	
	
}

void playerDraw(Entity* self)
{
	if (!self)
		return;

	//TO DO ANYTHING RELEVANT HERE!
	//FOR NOW THE PLAYER HAS NO MODEL!
}

void playerTouch(Entity* self, Entity* toucher)
{
	Uint8 statusEffect;
	//Player's box
	//Min num
	float pX, pY, pZ;
	float pW, pH, pD;
	//Max num are the aboves combined

	//Toucher's box
	//Min nums
	float tX, tY, tZ;
	float tW, tH, tD;
	//Max num are the aboves combined

	if (!self || !toucher)
	{
		slog("Player is trying to touch/be touched by an error!");
		return;
	}

	pX = self->bounds.x + self->position.x;
	pY = self->bounds.y + self->position.y;
	pZ = self->bounds.z + self->position.z;
	pW = self->bounds.w;
	pH = self->bounds.h;
	pD = self->bounds.d;

	tX = toucher->bounds.x + toucher->position.x;
	tY = toucher->bounds.y + toucher->position.y;
	tZ = toucher->bounds.z + toucher->position.z;
	tW = toucher->bounds.w;
	tH = toucher->bounds.h;
	tD = toucher->bounds.d;

	//Check if we are touching
	if (pX <= tX + tW && pX + pW >= tX && pY <= tY + tH && pY + pH >= tY && pZ <= tZ + tD && pZ + pD >= tZ)
	{
		
		if (toucher->team == TEAM_ENEMY || toucher->team == TEAM_TRAP)
		{
			//slog("Player touched by enemy!");
			
			if (toucher->team != TEAM_TRAP)
			{
				self->hp -= toucher->damage;
			}
			

			if (toucher->isProj)
			{
				statusEffect = projectileCanStatus(toucher);
				switch (statusEffect)
				{
					case SE_FREEZE:
						self->isFrozen = 1;

						break;

					case SE_GRAVITY:

						self->reverseGravity = 1;
						break;

					case SE_QUAKE:
						//slog("QUAKE2");
						self->quake = 1;

						break;

					case SE_FLING:
						self->flinged = 1;
						slog("Touched fling!");

						break;

					default:

						break;
				}

				toucher->_inUse = 0;
				return;
				
			}

			if (toucher->role == ROLE_QUAKE_ENEMY)
			{
				//slog("I AM KILLING THE QUAKE DUDE!");
				self->quake = 1;
				toucher->_inUse = 0;
				return;
			}

			
		}

		//slog("TOUCHING");
		//Calculate overlap on each axis
		float overlapX = (pX + pW) - tX;
		float overlapY = (pY + pH) - tY;
		float overlapZ = (pZ + pD) - tZ;

		//Also calculate overlap from the opposite direction
		float overlapX2 = (tX + tW) - pX;
		float overlapY2 = (tY + tH) - pY;
		float overlapZ2 = (tZ + tD) - pZ;

		if (overlapX > overlapX2)
		{
			overlapX = overlapX2;
		}

		if (overlapY > overlapY2)
		{
			overlapY = overlapY2;
		}

		if (overlapZ > overlapZ2)
		{
			overlapZ = overlapZ2;
		}

		if (overlapX <= overlapY && overlapX <= overlapZ)
		{
			//Resolve X collision
			if (pX < tX)
				self->position.x -= overlapX;
			else
				self->position.x += overlapX;
		}
		else if (overlapY <= overlapX && overlapY <= overlapZ)
		{
			//Resolve Y collision
			if (pY < tY)
				self->position.y -= overlapY;
			else
				self->position.y += overlapY;
		}
		else
		{
			
			//Resolve Z collision
			if (pZ < tZ)
				self->position.z -= overlapZ;
			else
				self->position.z += overlapZ;
			
		}

	}
	else
	{
		//Not touching on the X
	}

}

GFC_Vector3D getForward(Entity* self)
{
	PlayerData* data;
	GFC_Vector3D offset = { 0 };

	if (!self)
	{
		return offset;
	}

	data = (PlayerData*)self->data;

	if (!data)
	{
		return offset;
	}

	float yaw = data->playerRotation.x;
	float pitch = data->playerRotation.y;
	

	offset.x = -1 * cosf(pitch) * sinf(yaw);
	offset.y = cosf(pitch) * cosf(yaw);
	offset.z = -1 * sinf(pitch);

	return offset;
}

void canAttack(Entity* player, Uint8 thing)
{
	PlayerData* data;

	if (!player)
	{
		slog("Failed to find player!");
		return;
	}

	data = (PlayerData*)player->data;

	if (!data)
	{
		return;
	}

	if (data->canAttack)
	{
		data->canAttack = 0;
	}
	else
	{
		data->canAttack = 1;
	}
}

