#pragma once
#include "G3DNode.h"
#include <set>

class G3DTriangle
{
public:
	int index;
	int tag = 0;
	G3DNode* nodes[3];

	G3DNode*& v1()
	{
		return nodes[0];
	}

	G3DNode*& v2()
	{
		return nodes[1];
	}

	G3DNode*& v3()
	{
		return nodes[2];
	}

	G3DTriangle(int _index, G3DNode* _v1, G3DNode* _v2, G3DNode* _v3, int _tag)
	{
		index = _index;
		v1() = _v1;
		v2() = _v2;
		v3() = _v3;
		tag = _tag;
	}

	void invalidate()
	{		
		nodes[0] = NULL;
		nodes[1] = NULL;
		nodes[2] = NULL;
	}

	bool hasNode(G3DNode* node)
	{
		if (node == v1())
		{
			return true;
		}
		else if (node == v2())
		{
			return true;
		}
		else if (node == v3())
		{
			return true;
		}

		return false;
	}
};

inline bool TriangleCompareLess(G3DTriangle* tri1, G3DTriangle* tri2)
{
	return tri1->index < tri2->index;
}

inline bool TriangleCompareGreater(G3DTriangle* tri1, G3DTriangle* tri2)
{
	return tri1->index > tri2->index;
}