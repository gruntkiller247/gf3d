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
	float ior;
	float thickness;
	float refractiveIndex;
}GlassData;

void glassFree(Entity* self);
void glassDraw(Entity* self);

Entity* glassEntityNew(float refractiveIndex, float ior, float thickness, GFC_Vector3D pos)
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

	if (!ior)
	{
		data->ior = 1.5f;
	}
	else
	{
		data->ior = ior;
	}

	if (!thickness)
	{
		data->thickness = 1.0f;
	}
	else
	{
		data->thickness = thickness;
	}

	if (!refractiveIndex)
	{
		data->refractiveIndex = 1.0f;
	}
	else
	{
		data->refractiveIndex = refractiveIndex;
	}

	self->role = ROLE_GLASS;
	self->free = glassFree;
	self->draw = glassDraw;
	self->color = GFC_COLOR_LIGHTBLUE;
	self->model = model;
	self->position = pos;
	self->ignoreGravity = 1;
	self->color.a = 0.5f;
	
	//self->scale = gfc_vector3d(10, 10, 10);
	self->bounds = self->model->mesh->bounds;

	//slog("Created glass at: %f, %f, %f", self->position.x,self->position.y, self->position.z );
	return self;
}

void glassDraw(Entity* self)
{
	GlassData* data;

	if (!self)
	{
		return;
	}

	data = (GlassData*)self->data;

	if (!data)
	{
		slog("Failed to find glass draw!");
		return;
	}

	//slog("Position: x: %f y: %f z: %f", self->position.x, self->position.y, self->position.z);

	gfc_matrix4_from_vectors(self->mat, self->position, self->rotation, self->scale);

	gf3d_model_glass_queue_render(self->model, self->mat, self->color,data->ior,data->thickness,data->refractiveIndex);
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

float getIor(Entity* self)
{
	GlassData* data;

	if (!self)
	{
		return;
	}

	data = (GlassData*)self->data;

	if (!data)
	{
		slog("Failed to find glass data for UBO!");
		return;
	}

	return data->ior;

}

float getThickness(Entity* self)
{
	GlassData* data;

	if (!self)
	{
		return;
	}

	data = (GlassData*)self->data;

	if (!data)
	{
		slog("Failed to find glass data for UBO!");
		return;
	}

	return data->thickness;

}

float getRefaction(Entity* self)
{
	GlassData* data;

	if (!self)
	{
		return;
	}

	data = (GlassData*)self->data;

	if (!data)
	{
		slog("Failed to find glass data for UBO!");
		return;
	}

	return data->refractiveIndex;

}