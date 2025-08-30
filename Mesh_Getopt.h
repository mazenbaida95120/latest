#pragma once
#include <string>
using namespace std;
int Mesh_Getopt(int narg, char** args, const char* varName, double& val);
int Mesh_Getopt(int narg, char** args, const char* varName, float& val);
int Mesh_Getopt(int narg, char** args, const char* varName, int& val);
int Mesh_Getopt(int narg, char** args, const char* varName, string& val);
int Mesh_Getopt(int narg, char** args, const char* varName);