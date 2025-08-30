#pragma once
#include <vector>
#include "G3DVector3.h"
#include <string>
class G3DPolygon
{
public:
	size_t index = 0;
	bool isLine = true;
	std::string material;
	std::string object_type;
	std::vector<G3DVector3> vertices;
	G3DVector3 normal;
	G3DVector3 center;
	G3DVector3 rgMin;
	G3DVector3 rgMax;
	
	void init();
	double GetArea();
	/// <summary>
	/// 
	/// </summary>
	/// <param name="pt"></param>
	/// <returns>0: outside, 1: inside, 2: on the boundary </returns>
	int IsPointInPolygon(G3DVector3 pt);

	double distance2Point(G3DVector3 pt);

	bool IsInPlane(G3DVector3 pt);
};

