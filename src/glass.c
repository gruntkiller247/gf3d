#include "simple_logger.h"
#include "gf3d_vgraphics.h"
#include "gf3d_pipeline.h"
#include "gf3d_commands.h"
#include "gf3d_buffers.h"
#include "gf3d_swapchain.h"
#include "gf2d_sprite.h"
#include "gfc_vector.h"
#include "gf3d_mesh.h"
#include "gf3d_obj_load.h"
#include "entity.h"

#include "glass.h"
#include "model.h"

typedef struct
{
	Uint8 tem;
}GlassData;

void glassFree(Entity* self);
void glassDraw(Entity* self);

Entity* glassEntityNew(float refractiveIndex, GFC_Vector3D pos)
{
	Entity* self;
	GlassData* data;
	Model* model;
	int c;

	self = entityNew();

	if (!self)
	{
		slog("Failed to create Glass!");
		return NULL;
	}

	model = model_load("models/glass/glass.json");

	if (!model)
	{
		slog("Failed to make Glass' Model!");
		return NULL;
	}

	self->data = malloc(sizeof(GlassData));

	data = (GlassData*)self->data;

	if (!data)
	{
		slog("Failed to create Glass Data!");
		self->_inUse = 0;
		return NULL;
	}

	self->role = ROLE_GLASS;
	self->free = glassFree;
	self->draw = glassDraw;
	self->color = GFC_COLOR_LIGHTBLUE;
	self->model = model;
	self->position = pos;
	self->scale = gfc_vector3d(10, 10, 10);
	self->ignoreGravity = 1;
	self->color.a = 0.5f;

	//slog("Created glass at: %f, %f, %f", self->position.x,self->position.y, self->position.z );
	return self;
}

void glassDraw(Entity* self)
{
	if (!self)
	{
		return;
	}

	//slog("Position: x: %f y: %f z: %f", self->position.x, self->position.y, self->position.z);

	gfc_matrix4_from_vectors(self->mat, self->position, self->rotation, self->scale);

	gf3d_model_glass_queue_render(self->model, self->mat, self->color);
}

void glassFree(Entity* self)
{
	if (!self)
	{
		return;
	}

	if (self->data)
	{
		free(self->data);
		self->data = NULL;
	}
}