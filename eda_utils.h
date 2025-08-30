/*******************************************************************/
/*    Copyright (c) 1989-2020 by Spatial Corp.                     */
/*    All rights reserved.                                         */
/*    Protected by U.S. Patents 5,257,205; 5,351,196; 6,369,815;   */
/*                              5,982,378; 6,462,738; 6,941,251    */
/*    Protected by European Patents 0503642; 69220263.3            */
/*    Protected by Hong Kong Patent 1008101A                       */
/*******************************************************************/
// This file is intended for use with Spatial's samples only.
// The interfaces and implementations may change at any time without prior notice.
// Do not include these files in your code directly, but instead copy the contents
// into appropriate header and cpp files in your application.


#ifndef EDA_UTILS_HEAD
#define EDA_UTILS_HEAD

// Required to directly call the underlying meshgems functions
extern "C" {
	//#include "meshgems/tetra_hpc.h"
#include "meshgems/cvm.h" // in MG2.14 - same typedef as tetra_hpc
#include "meshgems/meshgems.h"
//C2371	'meshgems_tetra_hpc_session_t': redefinition; different basic types	cmd_line_3dpm_vc16x64	E : \Customers\PhySim\ACIS_2022.1.0.0hf\include\meshgems\tetra_hpc.h	74
}
//#include "SPA3dPmTetraHpcSizeSpecification.hxx"
#include <memory>
#include <algorithm>
#include <vector>
//#include <unordered_map>
#include <map>
#include <set>
#include <string>

#include "stdafx.h"

// ACIS Attributes
#include "ga_api.hxx" 
#include "at_real.hxx"
// ACIS Cellular Topology
#include "cell2d.hxx"
#include <string>
#include "G3DModel.h"
#include "MeshOption.h"

class Polyhedral_Model;
class ACIS_Geometry_Model;

namespace EDAUtils
{
	struct face_geo_props // surface mesh
	{
	public:
		face_geo_props() {};
		int precedence = 0;
		double mesh_size = 0.0;
		double mesh_min_size = 0.0;
		bool isSmallFace = false;
	};
	typedef std::map<meshgems_integer, std::shared_ptr<face_geo_props>> mp_faceid2props;

	struct SurfaceMeshGeoPropertyData
	{
		SurfMeshGeoProperty globalGeoProps;
		mp_faceid2props faceId2PropsMap;
	};

	struct cell_subdom_constraints // volume mesh (tetra_hpc)
	{
	public:
		cell_subdom_constraints() :
			//sizeSpec(NULL), 
			seed_face_tag(0), gradation(1.05), hmin(0), hmax(0),
			seed_type(0), seed_idx(-1), seed_orientation(0), tag_precedence(0) {};
		//Spa3dpm::TetraHpcSizeSpecification* sizeSpec;// uninitialized
		//meshgems_cvm_size_specification_t* sizeSpec; // only one is needed for volume meshing? 
		int seed_face_tag;
		double gradation; // 1.05 default in 3DPM 
		double hmin; // minimum cell size in the subdomain
		double hmax; // maximum cell size in the subdomain
		int seed_type; // subdomain seed element type of the subdomain, MESHGEMS_MESH_ELEMENT_TYPE_UNKNOWN(0),TRIA3/TRIA(2000), QUAD4/QUAD(3000)
		int seed_idx; // the subdomain seed element index of the subdomain.
		int seed_orientation;//subdomain seed element orientation of the subdomain, MESHGEMS_MESH_ELEMENT_TYPE_UNKNOWN(0), FORWARD(1), REVERSE(-1)
		int tag_precedence;
		//CELL3D* cell; // only consider CELL3D
	};
	typedef std::map<meshgems_integer, std::shared_ptr<cell_subdom_constraints>> mp_domIdx2props;

	//typedef std::set<std::shared_ptr<cell_subdom_constraints>> set_cellprops;
	/**
	 * @brief import an ACIS part file
	 * @param iSourcefile (in)
	 * @param iEntities (in): entity list to be popoulated
	 * @param hasCellularTopolog (in/out) : input - ture/false means disable/enable cell recomputation upon import;
	 *										output - true/false means CT is/isn't attached to restored bodiese
	 * @return acis outcome
	*/
	outcome restore_acis_part(const std::string iSourcefile, ENTITY_LIST& iEntities, bool& hasCellularTopolog, const bool doSolid3DOnly);

	/**
	 * @brief Construct a map between MeshGems face_id and mesh size
	 * @param iCss : working 3DPM CADSurf session
	 * @param bodies :  ACIS entities used to create the working CADSurf session
	 * @param faceProps : map to be populated
	 * @return :
	*/
	void get_face_geo_props_bodies(const Spa3dpm::CadSurfSession& iCss, ENTITY_LIST& bodies, SurfaceMeshGeoPropertyData& faceProps, int FINE);

	/**
	 * Type for functions that defines an implicit sizemap by the geometric approximation on a parametric surface
	 * @param fid (in) : the id of the working cad_face
	 * @param user_data (in): a generic user pointer
	 * @param geometric_approximation(out) : the associated geometic approximation (angle in degree). (0 means none)
	 * @param tolerance(out) : the associated tolerance (distance). (0 means none) // chordal_error
	 * @param size_min(out) : the associated min size. (0 means none)
	 * @param size_max(out) : the associated max size. (0 means none)
	 * @return error code (STATUS_OK means that size was set)
	 *
	 */
	meshgems_status_t size_gemo_cad_face_fn(meshgems_integer fid, double* geometric_approximation, double* tolerance, double* size_min, double* size_max, void* user_data);

	/**
	* \ingroup mesh_subdomains
	* Implementation declaration of how the subdomain seed description of a mesh subdomain are obtained.
	* @param[in]	isd	(in): index of subdomain seed description from 1 to nbsd
	* @param[out]	subdomain_tag (out)	: integer containing the tag used for the elements belonging to the subdomain
	* @param[out]	seed_type (out)	: integer containing the subdomain seed element type of the subdomain
	* @param[out]	seed_idx (out): integer containing the subdomain seed element index of the subdomain
	* @param[out]	seed_orientation (out): integer containing the subdomain seed element orientation of the subdomain
	*                                    (A positive normal, with RHR, is assumed to point toward the OUTSIDE <Xiaorui fixed meshgems' header description> of the subdomain).
	*									 Value can be
	*                                    MESH_ORIENTATION_FORWARD or MESH_ORIENTATION_REVERSE (-1, indicating normal is pointing outwards)
	* @param	user_data: a user pointer.
	* @return a status code
	*/
	meshgems_status_t tetra_hpc_mesh_get_subdomain_description_impl(meshgems_integer isd, meshgems_integer* subdomain_tag, meshgems_integer* seed_type, meshgems_integer* seed_idx, meshgems_integer* seed_orientation, void* user_data);

	void get_tetra_hpc_messages(Spa3dpm::TetraHpcSession& isession, const Spa3dpm::Mesh& iSurfM);

	void get_cadsurf_messages(Spa3dpm::CadSurfSession& iCadsurf, const int isDiscrete = 0, const std::string dumpFilePath = "");
}

/// <summary>
/// load mesh from Spa3dpm::Mesh and assign the attributes
/// </summary>
/// <param name="g3dModel">The mesh model of Physim</param>
/// <param name="vMesh">The mesh model of 3D precise mesh</param>
/// <param name="facetMesh">polyhedrals of each body</param>
/// <param name="acis_model">geometry model</param>
void dump_G3Dmesh_data2(G3DModel& g3dModel, const Spa3dpm::Mesh& vMesh, Polyhedral_Model& facetMesh, ACIS_Geometry_Model& acis_model);

bool checkBodyMissingInMesh(const Spa3dpm::Mesh& iMesh, const ENTITY_LIST& iCells, ACIS_Geometry_Model& acis_model);

void save_surfaceMesh_vtk(const Spa3dpm::Mesh& surfMesh, const char* fileName);
void save_edgeMesh_vtk(const Spa3dpm::Mesh& surfMesh, const char* fileName);
void save_edgePoint_vtk(const Spa3dpm::Mesh& surfMesh, const char* fileName);
void save_pointMesh_vtk(const Spa3dpm::Mesh& surfMesh, const char* fileName);

inline void export2Sat(ENTITY_LIST& ents, std::string fileName)
{
	FileInfo info;
	info.set_product_id("ACIS 3DPM Sample");
	info.set_units(1.0);
	outcome result = api_set_file_info((FileIdent | FileUnits), info);

	FILE* ofile = fopen(fileName.c_str(), "w");
	api_save_entity_list(ofile, TRUE, ents);
	fclose(ofile);
}

inline void export2Sat(ENTITY* ent, std::string fileName)
{
	FileInfo info;
	info.set_product_id("ACIS 3DPM Sample");
	info.set_units(1.0);
	outcome result = api_set_file_info((FileIdent | FileUnits), info);

	FILE* ofile = fopen(fileName.c_str(), "w");
	ENTITY_LIST ents;
	ents.add(ent);
	api_save_entity_list(ofile, TRUE, ents);
	fclose(ofile);
}

#endif//EDA_UTILS_H