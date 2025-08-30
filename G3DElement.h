#pragma once
#include "G3DVector3.h"
#include <vector>
#include <list>
class G3DModel;
class G3DNode;
static int TetEdges[6][2] = { {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3} };
static int enoEdges[6][2] = { {2, 3}, {3, 1}, {1, 2}, {0, 3}, {2, 0}, {0, 1} };
static int TetEdgeFaces[6][2] = { {0, 2}, {0, 1}, {1, 2}, {0, 3}, {2, 3}, {1, 3} };
static int TetFaces[4][3] = { {0, 1, 2}, {0, 2, 3}, {0, 3, 1}, {2, 1, 3} };
static int vnofaces[4] = { 3, 1, 2, 0 };
class G3DElement
{
public:
	G3DNode* IE[4];
	double quality = 0.0;
	double eSizeSquare = 0.0;
	bool isValid = true;
	bool isActive = true;
	int ITYPE = 304;
	int IEL = 0;
	uint8_t IMAT = 1, IPCT = 100, INET = 1;
	int iBody = 0;
	int iDomain = 0;
	G3DVector3 getCenter();
	G3DVector3 getCenter2();
	G3DVector3 getInPoint(double sa,double sb,double sc,double sd);
	G3DElement() 
	{
		IE[0] = NULL;
		IE[1] = NULL;
		IE[2] = NULL;
		IE[3] = NULL;
	};
	G3DElement(G3DNode* node0, G3DNode* node1, G3DNode* node2, G3DNode* node3)
	{
		IE[0] = node0;
		IE[1] = node1;
		IE[2] = node2;
		IE[3] = node3;
	};
	G3DElement(G3DNode* node0, G3DNode* node1, G3DNode* node2, G3DNode* node3, int tag)
	{
		IE[0] = node0;
		IE[1] = node1;
		IE[2] = node2;
		IE[3] = node3;
		iDomain = tag;
	};
	void setAtt(G3DElement* elem)
	{
		this->IMAT = elem->IMAT;
		this->IPCT = elem->IPCT;
		this->INET = elem->INET;
	};
	void setids(G3DNode* id0, G3DNode* id1, G3DNode* id2, G3DNode* id3);
	double getVolume();
	G3DElement* getNeigh(int iFace);

	double computeQualityCubic();
	double computeQualityCubic( G3DNode* node,G3DVector3 nwPosition);
	double computeVolume(G3DNode* node, G3DVector3 nwPosition);
	double computeQuality();
	bool hasNode(G3DNode* node);
	bool hasPoint(double x,double y,double z);
	int countNode(G3DNode* nid);

	G3DNode* getNoFace(G3DNode* node1, G3DNode* node2, G3DNode* node3);
	void computeMaxSize();
	void computeMinSize();
	bool checkSameNode();
	void display();

	void invalidate()
	{
		isValid = false;
		IE[0] = NULL;
		IE[1] = NULL;
		IE[2] = NULL;
		IE[3] = NULL;
	}

	G3DNode* getVertex(int vid)
	{
		return IE[vid];
	};
};

double tetVolume(G3DVector3 v1, G3DVector3 v2, G3DVector3 v3, G3DVector3 v4);
double tetMeshQualityCubic(G3DVector3 v1, G3DVector3 v2, G3DVector3 v3, G3DVector3 v4, double& vol);

double tetMeshQualityCubic(G3DNode* v1, G3DNode* v2, G3DNode* v3, G3DNode* v4, double& vol);
double tetMeshQualityCubic(G3DNode* v1, G3DNode* v2, G3DNode* v3, G3DNode* v4);
double tetMeshQualityCubic(G3DVector3 v1, G3DVector3 v2, G3DVector3 v3, G3DVector3 v4);

inline bool compareQualityLess(G3DElement* e1, G3DElement* e2)
{
	return e1->quality < e2->quality;
}

inline bool compareElemSizeLess(G3DElement* e1, G3DElement* e2)
{
	return e1->eSizeSquare < e2->eSizeSquare;
}

inline bool compareElemSizeGreater(G3DElement* e1, G3DElement* e2)
{
	return e1->eSizeSquare > e2->eSizeSquare;
}
