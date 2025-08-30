#pragma once
#include "G3DVector3.h"
#include <set>
class G3DTriangle;
class G3DElement;
enum PositionType :int
{
	InsideBody = 0,
	OnFace = 1,
	OnCurve = 2,
	OnPoint = 3
};
static int id_base = 0;

class G3DNode
{
public:

	int index;

	G3DVector3 position;
	bool isValid = true;
	bool isActive = true;
	int tag = 0;
	bool isOnBoundary = false;
	PositionType positionType = OnFace;
	std::vector<G3DTriangle*> triangles;
	std::vector<G3DElement*> elements;

	std::set<G3DNode*> neighbors;
	bool hasFaceNeighbour(G3DNode* vid);
	bool hasNeighbour(G3DNode* vid);
	G3DNode() {};
	G3DNode(int _index, double _x, double _y, double _z, int _tag)
	{
		index = _index;
		position.x = _x;
		position.y = _y;
		position.z = _z;
		tag = _tag;
	}
	~G3DNode() 
	{
		int debug = 1;
	};
	G3DNode(int _index, G3DVector3 _position, int _tag)
	{
		index = _index;
		position = _position;
		tag = _tag;
	}
	
};

inline bool G3DNodeIndexCompareLess(G3DNode* node1, G3DNode* node2)
{
	return node1->index < node2->index;
}

inline bool G3DNodeNeighborCompareLess(G3DNode* node1, G3DNode* node2)
{
	return node1->neighbors.size() < node2->neighbors.size();
}

inline bool G3DNodeNeighborCompareGreater(G3DNode* node1, G3DNode* node2)
{
	return node1->neighbors.size() > node2->neighbors.size();
}
