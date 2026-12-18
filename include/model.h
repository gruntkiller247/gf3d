#ifndef __MODEL_H__
#define __MODEL_H__
#include "gf3d_pipeline.h"
#include "gf3d_mesh.h"
#include "simple_logger.h"

typedef struct
{
	int					_refCount;	//How many entities exist that want to draw this
	Texture*			texture;	//Texture memory pointer
	Mesh				*mesh;		//GPU handles for mesh data
	//VkDescriptorSet*	descriptorSet; //
	GFC_TextLine	fileName;

}Model;

typedef struct
{
    GFC_Matrix4     model;
    GFC_Matrix4     view;
    GFC_Matrix4     proj;
    GFC_Vector4D    color;

	GFC_Vector4D ambientColor;
	GFC_Vector3D sun;
}ModelUBO;

typedef struct
{
	GFC_Matrix4     model;
	GFC_Matrix4     view;
	GFC_Matrix4     proj;
	GFC_Vector4D    color;

	float ior;
	float thickness;
	float refractionStr;

	GFC_Vector4D ambientColor;
}GlassUBO;


Model* model_load(const char* filename);

//IDK Some void function
//void 

void model_init_system(Uint32 modelCount);

Pipeline* model_get_pipeline();

void model_free(Model* model);

//void model_queue_render(Model* model, GFC_Matrix4 mat, GFC_Color colormod);
void gf3d_model_queue_render(Model* model, GFC_Matrix4 mat, GFC_Color colormod);

//ModelUBO gf3d_model_get_ubo(GFC_Matrix4 modelMat, GFC_Color colorMod);

Model* get_by_filename(const char* filename);

void gf3d_model_glass_queue_render(Model* self, GFC_Matrix4 mat, GFC_Color colormod, float ior, float thickness, float refaction);

#endif