/*******************************************************************/
/*    Copyright (c) 2023-2025 by Physim.                     */
/*    All rights reserved.                                         */
/*******************************************************************/
// created  : June 16, 2023
// author   : Sanshan Tu
#pragma once
#include <string>
#include "G3DVector3.h"
#include "G3DElement.h"
#include "SPA3dPm.hxx"
#include "G3DNode.h"
#include "G3DMaterial.h"
using namespace std;
#ifndef _WIN32
static char* _strupr(char* str)
{
	char* ptr = str;
	while (*ptr != '\0') {
		if (islower(*ptr))
			*ptr = toupper(*ptr);
		ptr++;
	}
	return str;
}
#endif

struct Segment
{
	G3DNode* node1 = 0;
	G3DNode* node2 = 0;
	int id_edge = 0;
	Segment() {}
	Segment(G3DNode* _node1, G3DNode* _node2, int tag)
	{
		node1 = _node1;
		node2 = _node2;
		id_edge = tag;
	}
};

struct G3DPortEdge
{
	int index = 0;
	string Name;
	vector<Segment> segments;
};


class G3DModel
{
public:
	/// <summary>
	///  model name, typically this file¡¯s base name, 	character * 80
	/// </summary>
	string MODELNAME = "Model from Physim-Tmesh";
	/// <summary>
	/// number of material name list
	/// </summary>
	int NMAT = 0;
	G3DMaterial* materials = 0;
	/// <summary>
	/// number of net name list
	/// </summary>
	int NNET = 0;
	string* nets = 0;
	/// <summary>
	/// number of nodes
	/// </summary>
	int NNP = 0;
	/// <summary>
	/// number of elements
	/// </summary>
	int NEL = 0;
	/// <summary>
	/// number of constraint equations
	/// </summary>
	int NCEQ = 0;
	/// <summary>
	/// 1 for mm, 2 for um. Default is 1(mm)
	/// </summary>
	int IUNIT = 1;
	bool hasNet = true;

	int nMeshDomain = 0;

	vector<G3DNode*> nodes;
	vector<G3DElement*> elements;
	vector<G3DTriangle*> triangles;
	vector<G3DPortEdge> port_edges;

	void computeDomains();

	G3DModel() {};
	G3DModel(string filename) { loadfromfile(filename); };
	void save(string filename);
	void savePortLine(string filename);
	void loadfromfile(string filename);
	void loadfromvtkfile(string filename);
	void loadfromacis(const Spa3dpm::Mesh& vMesh);

	void reportMeshQuliaty();

	void write_mesh_vtk(string fileName);
	void write_surface_mesh_vtk(string fileName);
	int removeInvalidNodes();
	int removeInvalidElements();
};

