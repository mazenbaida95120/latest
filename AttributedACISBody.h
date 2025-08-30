#pragma once
#include <string>
#include <body.hxx>
#include <lists.hxx>
#include <at_iprcd.hxx>
#include <vector>
#include "Mesh_Atrributes.h"
#include "G3DPolygon.h"
#include "G3DModel.h"
#include <fstream>
#include <queryapi.hxx>
#include "G3DMaterial.h"
using namespace std;

struct AttributedACISBody
{
	int index = 0;
	int index_input = 0;
	string materialName = "Air";
	string netName = "Dummy";
	string objectType = "METAL";
	string bodyName = "unknown";
	double meshSize = 0.0;
	double vol = 0.0;
	int precedence = 0;

	int dim = 3;

	int tag = 1;

	int matid = 0;
	int netid = 0;
	BODY* body;
	AttributedACISBody() {};
	AttributedACISBody(BODY* _body);
	int num_cells = 0;
	size_t num_elems = 0;
};

class ACIS_Geometry_Model
{
public:
	vector<G3DMaterial> materials;

	vector<string> nets;

	vector<AttributedACISBody> bodies;

	vector<G3DPolygon> constraint_polygons;

	void loadfromACISEntities(ENTITY_LIST& entities);

	void add_precedence_from_attributes();

	bool unite_bodies(ENTITY_LIST& res_bodies);

	bool imprint_bodies(ENTITY_LIST& res_bodies);

	int remove_invalid_cells(ENTITY_LIST& entities);

	int checkMissingBodies(ENTITY_LIST& union_cells);

	void loadMaterialAttributsFromFile(string materilFileName);
};

inline bool isValid2DBody(string objType)
{
	if (objType == "CT" || objType == "Source" || objType == "Sink" || objType == "PORT")
	{
		return true;
	}

	return false;
}

bool check_Cell_Precedence(ENTITY_LIST& union_cells);

double getModelDiagonal(ENTITY_LIST& entities);

bool searchSourceSink(ACIS_Geometry_Model& acis_model, G3DModel& g3dModel, string dumpFileName);

bool searchPort(ACIS_Geometry_Model& acis_model, G3DModel& g3dModel, string dumpFileName);

bool searchPortLine(ACIS_Geometry_Model& acis_model, Spa3dpm::Mesh surfMesh, Spa3dpm::CadSurfSession cadsurf,G3DModel& g3dModel);

bool isIntersect(double x1, double x2, double y1, double y2);