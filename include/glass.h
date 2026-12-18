#ifndef __GLASS_H
#define __GLASS_H
#include "gf3d_pipeline.h"
#include "gfc_matrix.h"
#include "model.h"

/*
typedef struct
{
	Uint8  _inUse;
	Model* model;
	float refractiveIndex;
}Glass;
*/



Entity* glassEntityNew(float refractiveIndex, GFC_Vector3D pos);

#endif