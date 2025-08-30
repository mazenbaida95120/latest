#pragma once
#ifndef G3DVector3_H
#define G3DVector3_H
#include <vector>
#include <exception>
#include <stdexcept>
struct G3DVector3
{
public:
	double x,y,z;
	G3DVector3()
	{
		x = 0.0;
		y = 0.0;
		z = 0.0;
	}
	G3DVector3(double vecx, double vecy, double vecz)
	{
		x = vecx;
		y = vecy;
		z = vecz;
	}
	double Length();
	double SquaredLength();

	G3DVector3  	operator+(const G3DVector3& vec)const;
	G3DVector3   	operator-(const G3DVector3& vec)const;
	G3DVector3   	operator*(const double v)const;
	double   	operator*(const G3DVector3& vec)const;
	G3DVector3   	operator/(const double v)const;
	G3DVector3   	operator-()const;
	G3DVector3& operator+=(const G3DVector3& vec);
	G3DVector3& operator-=(const G3DVector3& vec);
	G3DVector3& operator*=(const double v);
	G3DVector3& operator/=(const double v);
	bool   	operator==(const G3DVector3& vec)const;
	bool   	operator!=(const G3DVector3& vec)const;
	double & operator[](int id)
	{
		if (id == 0)return x;
		else if (id == 1)return y;
		else if (id == 2)return z;
		else
		{
			std::out_of_range("Wrong index for G3DVector3");
		}
	}
	friend G3DVector3 operator*(const double v, const G3DVector3& vec);

	friend G3DVector3 cross(const G3DVector3& vec1, const G3DVector3& vec2);
	friend double dot(const G3DVector3& vec1, const G3DVector3& vec2);
};
#endif // !G3DVector3_H
