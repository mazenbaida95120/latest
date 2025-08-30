/*******************************************************************/
/*    Copyright (c) 2023-2025 by Physim.                     */
/*    All rights reserved.                                         */
/*******************************************************************/
// created  : June 16, 2023
// author   : Sanshan Tu

#pragma once
#include <vector>
#include "lists.hxx"
#include "get_top.hxx"
#include "af_api.hxx"

#include "stdio.h"
#include "kernapi.hxx"
#include "fct_utl.hxx"
#include "face.hxx"
#include "edge.hxx"
#include <assert.h>
#include <string>
#include "rnd_api.hxx"
#include "facet_options.hxx"
#include "transf.hxx"
#include "getowner.hxx"
#include "surface.hxx"
#include "surdef.hxx"
#include "body.hxx"
#include "G3DVector3.h"
#include <string>
#include "SPA3dPm.hxx"
#include "RTree.h"
#include "G3DMaterial.h"
using namespace std;
#define NDIV 50
class G3DModel;
class G3DElement;
struct Triangle
{
	int index = 0;
	int id1 = 0;
	int id2 = 0;
	int id3 = 0;
	int volume = 0;
	bool isActive = true;
	double area = 0.0;
	double rgmin[3], rgmax[3];
	ENTITY* face;
	int iface = -1;

	Triangle() {}
	Triangle(int _id1, int _id2, int _id3, ENTITY* _tag)
	{
		id1 = _id1;
		id2 = _id2;
		id3 = _id3;
		face = _tag;
	}

	Triangle(int _id1, int _id2, int _id3, int _tag)
	{
		id1 = _id1;
		id2 = _id2;
		id3 = _id3;
		iface = _tag;
	}
};

struct G3DFace
{
	std::vector<Triangle*> triangles;
	SPAposition minPos;
	SPAposition maxPos;
	G3DFace() {};
};

struct Volume
{
	string bodyName = "unknown";
	bool badTopology = false;
	string materialName = "Air";
	string netName = "Dummy";
	string objectType = "METAL";

	double meshSize = 1.0;
	int precedence = 0;
	int id = 0;
	int matid = 0;
	int netid = 0;
	int bodyIndex = 0;
	int bodyIndex_input = 0;
	RTree<Triangle*, double, 2>* treeXY;
	RTree<Triangle*, double, 2>* treeYZ;
	RTree<Triangle*, double, 2>* treeZX;
	SPAposition minPos;
	SPAposition maxPos;
	vector<int>* SonVolumes = 0;
	double vol = 0.0;
	vector<G3DFace> faces;
	std::vector<Triangle*> triangles;

	BODY* body;

	int dim = 3;

	int portIndex = 0;

	double xstep = 0.0;
	double ystep = 0.0;
	double xmin = 0.0;
	double ymin = 0.0;
	size_t numElements = 0;
	void init(vector<SPAposition>& vertices);
};

inline bool VolumeCompare(Volume& a, Volume& b)
{
	return a.precedence > b.precedence;
}

inline bool VolumeIndexCompare(Volume& a, Volume& b)
{
	return a.bodyIndex > b.bodyIndex;
}

inline bool VolumeInputIndexCompare(Volume& a, Volume& b)
{
	return a.bodyIndex_input < b.bodyIndex_input;
}

class ACIS_Geometry_Model;

struct AttributedACISBody;

class Polyhedral_Model
{

public:
	SPAposition minPos;
	SPAposition maxPos;
	std::vector<G3DMaterial> materials;
	std::vector<string> nets;

	std::vector<SPAposition> vertices;
	std::vector<Triangle*> triangles;
	std::vector<Volume> volumes;
	void assignModelMaterial(G3DModel& model);
	void removeExposedAir(G3DModel& model);

	int num_badTopology = 0;

	bool isPointInModel(SPAposition point);

	int isElementInVolume(G3DElement* elem, Volume& volume);

	int isElementInVolumeXP(G3DElement* elem, Volume& volume);
	int isElementInVolumeXN(G3DElement* elem, Volume& volume);
	int isElementInVolumeYP(G3DElement* elem, Volume& volume);
	int isElementInVolumeYN(G3DElement* elem, Volume& volume);
	int isElementInVolumeZP(G3DElement* elem, Volume& volume);
	int isElementInVolumeZN(G3DElement* elem, Volume& volume);

	int isPointInVolume(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeXP(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeXN(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeYP(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeYN(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeZP(SPAposition point, Volume& volume, bool& re_compute);
	int isPointInVolumeZN(SPAposition point, Volume& volume, bool& re_compute);

	int numRayVolumeXP(SPAposition point, Volume& volume);
	int numRayVolumeXN(SPAposition point, Volume& volume);
	int numRayVolumeYP(SPAposition point, Volume& volume);
	int numRayVolumeYN(SPAposition point, Volume& volume);
	int numRayVolumeZP(SPAposition point, Volume& volume);
	int numRayVolumeZN(SPAposition point, Volume& volume);

	void write_mesh_vtk(string fileName);
	void write_mesh_vol(string fileName);
	void write_mesh_vtk(Volume& volume, string fileName);
	void getRange(SPAposition& _minPos, SPAposition& _maxPos);
	void init();
};

/// <summary>
/// extract the surface mesh of bodies,the surface mesh of each body is a polyhedral,
/// </summary>
/// <param name="bodies">in: input gemetry entities</param>
/// <param name="acis_model">in: geometry model</param>
/// <param name="iMesh">in: Surface mesh results</param>
/// <param name="cadsurf">in: Bridge between geo and mesh</param>
/// <param name="polyhedralModel">out: model of polyhedrals</param>
/// <returns></returns>
bool CreatePolyhedralsFromSurfaceMesh(ENTITY_LIST& bodies, ACIS_Geometry_Model& acis_model, Spa3dpm::Mesh& iMesh, Spa3dpm::CadSurfSession cadsurf, Polyhedral_Model& polyhedralModel);