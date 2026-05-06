#ifndef OBJ_LOADER_H

#define OBJ_LOADER_H

#include"Utility.h"
#include"RawModel.h"
#include"ModelLoader.h"
#include"Model.h"
#include"Structs.h"

namespace OBJLoader
{
	struct Vertex
	{
		Vector3<GLfloat> position;
		
		GLint texture_index = -1;
		GLint normal_index = -1;
		
		ref_ptr<Vertex> duplicate_vertex;

		GLuint index;

		Vertex(GLuint index, Vector3<GLfloat> position);
		bool isValid();
		
	};

	std::optional<RawModel> loadOBJToRawModel_OLD(const std::string& file_name, ModelLoader& loader, bool require_texture_coordinates = false); //TODO //!OLD!!

	std::optional<Model> loadOBJToModel_OLD(const std::string& file_name, bool require_texture_coordinates = false);
	//TODO NEW LOADER
	std::optional<Model> loadOBJToModel(const std::string& file_name, bool require_texture_coordinates = false);
};

#endif // !OBJ_LOADER_H

