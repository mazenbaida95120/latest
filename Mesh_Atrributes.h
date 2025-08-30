#pragma once
#include <string>
#include <body.hxx>
#include <lists.hxx>
#include <at_iprcd.hxx>
#include <vector>
using namespace std;
string getBodyName(ENTITY* body);
string getBodyMaterial(ENTITY* body);
string getBodyNet(ENTITY* body);
string getBodyObjectType(ENTITY* body);
int getCellPrecedence(ENTITY* body);
int getCellBodyIndex(ENTITY* body);
int getBodyPrecedence(ENTITY* body);
double getBodyMeshSize(ENTITY* body);