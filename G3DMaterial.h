#pragma once
#include <string>
struct G3DMaterial
{
	int index=0;
	std::string Name="";
	int rank = 0;
	double Sigma = 0.0;
	double Epsilon = 1.0;
	double Mu = 0.0;
	double ETangent = 0.0;
	G3DMaterial()
	{

	}

	G3DMaterial(std::string _name, int _rank)
	{
		Name = _name;
		rank = _rank;
	}
};

inline bool G3DMaterialCompare(G3DMaterial& mat1, G3DMaterial mat2)
{
	return mat1.rank < mat2.rank;
}