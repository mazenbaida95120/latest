/*******************************************************************/
/*    Copyright (c) 2023-2025 by Physim.                     */
/*    All rights reserved.                                         */
/*******************************************************************/
// created  : June 16, 2023
// author   : Sanshan Tu
#pragma once
#include "SPA3dPmSessions.hxx"
#include <string>

struct SurfMeshGeoProperty
{
	double min_size = 0.0;
	double max_size = 0.0;
	double chordal_error = 0.0001;
	double approx_angle = 8.0;
};

struct MeshOption
{

	double diagonalSize = 0.0;
	int USE_LOCAL_GEOMETRIC_SIZE = 1; // 3DPM-CadSurf

	double max_size = 0.0;
	double min_size = 0.0;
	double approx_angle = 8.0;
	double gradation2d = 2.0;
	double gradation3d = 2.0;
	int nthreads = 4;

	int flag_max_size = 0;
	int flag_min_size = 0;
	int flag_approx_angle = 0;
	int flag_fine = 0;
	int flag_coarse = 0;
	int flag_gradation2d = 0;
	int flag_gradation3d = 0;
	int flag_nthreads = 0;
	int flag_peel = 0;

	int flag_noboolean = 0;

	double bool_tol = 1.0e-6;
	int flag_bool_tol = 0;

	double clean_tol = 1.0e-4;
	int flag_clean_tol = 0;

	int flag_material = 0;

	std::string materialFileName;

	std::string inputFileName;
	std::string inputWholeFileName;

	void printHelp();

	int getOptionFromCMD(int argc, char* argv[]);

	void printUserSettings();

	SurfMeshGeoProperty getGlobalSurfMeshGeoProp(double globalDiagonal);

	Spa3dpm::Parameters getCadSurfParams();

	Spa3dpm::Parameters getCleanParams();

	Spa3dpm::Parameters getTetHpcParams();
};

