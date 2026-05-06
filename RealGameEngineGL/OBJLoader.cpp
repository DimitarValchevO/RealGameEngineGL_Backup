#include "OBJLoader.h"

#include "Vector3.h"
#include "Vector2.h"

#include<sstream>
#include<iostream>

//https://gamedev.stackexchange.com/questions/26601/how-to-correctly-export-uv-coordinates-from-blender
//https://blender.stackexchange.com/questions/80482/blender-exporting-incorrect-uv-map-for-obj
//https://gamedev.stackexchange.com/questions/140132/how-can-i-use-blender-style-uvs-and-not-per-vertex-in-opengl#:~:text=You%20can%20use%20the%20blender%20UV%20in%20openGL,thus%20each%20vertex%20has%20its%20own%20UV%20coord

OBJLoader::Vertex::Vertex(GLuint index, Vector3<GLfloat> position) :
	index(index),
	position(position)
{
}

bool OBJLoader::Vertex::isValid()
{
	return texture_index != -1 && normal_index != -1;
}

std::optional<RawModel> OBJLoader::loadOBJToRawModel_OLD(const std::string& file_name, ModelLoader& loader, bool require_texture_coordinates)
{

	auto content_optional = Utility::readFileIntoString(file_name);

	if (!content_optional.has_value())
	{
		return {};
	}

	bool initialized_new_vectors = false;

	auto& content = content_optional.value();

	auto vertex_array = std::vector<GLfloat>{};

	auto texture_coordinates_array = std::vector<GLfloat>{};
	auto texture_coordinates_old = std::vector<Vector2<GLfloat>>{};

	auto normals_array = std::vector<GLfloat>{};
	auto normals_old = std::vector<Vector3<GLfloat>>{};

	auto indices_array = std::vector<GLuint>{};

	auto line = std::string{};

	auto content_sstream = std::stringstream(content);

	auto faces_count = 0;
	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			auto temp = Vector3<GLfloat>(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3]));

			vertex_array.push_back(temp.x);
			vertex_array.push_back(temp.y);
			vertex_array.push_back(temp.z);
		}
		else if (line.starts_with("vt "))
		{
			texture_coordinates_old.push_back(Vector2<GLfloat>(std::stof(elements[1]), std::stof(elements[2])));
		}
		else if (line.starts_with("vn "))
		{
			normals_old.push_back(Vector3<GLfloat>(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3])));
		}
		else if (line.starts_with("f "))
		{
			faces_count++;
		}
		else
		{
			std::cout << "warning\n";
			continue;
		}
	}

	content_sstream = std::stringstream(content);

	auto normals_count = 0;
	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			continue;
		}
		else if (line.starts_with("vt "))
		{
			continue;
		}
		else if (line.starts_with("vn "))
		{
			continue;
		}
		else if (line.starts_with("f "))
		{
			if (!initialized_new_vectors)
			{
				texture_coordinates_array = std::vector<GLfloat>(texture_coordinates_old.size() * 2);
				//texture_coordinates_array.push_back(-1.f);
				//texture_coordinates_array.erase(texture_coordinates_array.end() - 1);

				//normals_array = std::vector<GLfloat>(normals_old.size() * 3);
				normals_array = std::vector<GLfloat>(faces_count * 9);
				//normals_array.push_back(-1.f);
				//normals_array.erase(normals_array.end() - 1);

				initialized_new_vectors = true;
			}

			auto v_sstream = std::stringstream(elements[1]);
			auto v = std::string{};

			auto v1_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v1_v.push_back(v);

			v_sstream = std::stringstream(elements[2]);
			auto v2_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v2_v.push_back(v);

			v_sstream = std::stringstream(elements[3]);
			auto v3_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v3_v.push_back(v);

			if (!require_texture_coordinates)
			{
				if (v1_v[1] == "") v1_v[1] = "0";
				if (v2_v[1] == "") v2_v[1] = "0";
				if (v3_v[1] == "") v3_v[1] = "0";
			}
			//


			auto	v1 = Vector3<GLuint>(std::stoi(v1_v[0]), std::stoi(v1_v[1]), std::stoi(v1_v[2])),
					v2 = Vector3<GLuint>(std::stoi(v2_v[0]), std::stoi(v2_v[1]), std::stoi(v2_v[2])),
					v3 = Vector3<GLuint>(std::stoi(v3_v[0]), std::stoi(v3_v[1]), std::stoi(v3_v[2]));

			auto vec3_temp = Vector3<GLfloat>{};
			auto vec2_temp = Vector2<GLfloat>{};

			auto current_vertex_index = GLuint{};

			//v1
			current_vertex_index = v1.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v1.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v1.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;
			
			
			//v1

			//v2
			current_vertex_index = v2.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v2.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v2.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;
			//v2

			//v3
			current_vertex_index = v3.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v3.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v3.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;
			//v3

		}
		else
		{
			std::cout << "warning\n";
			continue;
		}

	}

	if (!require_texture_coordinates && texture_coordinates_array.empty())
	{
		texture_coordinates_array = { 0.f, 0.f };
	}
	normals_array.resize(normals_count);
	return loader.loadToVAO(vertex_array, texture_coordinates_array, normals_array, indices_array);
} //OLD

std::optional<Model> OBJLoader::loadOBJToModel_OLD(const std::string& file_name, bool require_texture_coordinates)
{

	auto content_optional = Utility::readFileIntoString(file_name);

	if (!content_optional.has_value())
	{
		return {};
	}

	bool initialized_new_vectors = false;

	auto& content = content_optional.value();

	auto vertex_array = std::vector<GLfloat>{};

	auto texture_coordinates_array = std::vector<GLfloat>{};
	auto texture_coordinates_old = std::vector<Vector2<GLfloat>>{};

	auto normals_array = std::vector<GLfloat>{};
	auto normals_old = std::vector<Vector3<GLfloat>>{};

	auto indices_array = std::vector<GLuint>{};

	auto line = std::string{};

	auto content_sstream = std::stringstream(content);

	auto faces_count = 0;

	auto far_point_distance = 0.f;

	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			auto temp = Vector3<GLfloat>(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3]));

			vertex_array.push_back(temp.x);
			vertex_array.push_back(temp.y);
			vertex_array.push_back(temp.z);

			auto magnitude = temp.magnitude();
			if (magnitude > far_point_distance) far_point_distance = magnitude;
		}
		else if (line.starts_with("vt "))
		{
			texture_coordinates_old.push_back(Vector2<GLfloat>(std::stof(elements[1]), std::stof(elements[2])));
		}
		else if (line.starts_with("vn "))
		{
			normals_old.push_back(Vector3<GLfloat>(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3])));
		}
		else if (line.starts_with("f "))
		{
			faces_count++;
		}
		else
		{
			std::cout << "warning\n";
			continue;
		}
	}

	content_sstream = std::stringstream(content);

	auto normals_count = 0;
	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			continue;
		}
		else if (line.starts_with("vt "))
		{
			continue;
		}
		else if (line.starts_with("vn "))
		{
			continue;
		}
		else if (line.starts_with("f "))
		{
			if (!initialized_new_vectors)
			{
				texture_coordinates_array = std::vector<GLfloat>(texture_coordinates_old.size() * 2);
				normals_array = std::vector<GLfloat>(faces_count * 9);

				initialized_new_vectors = true;
			}

			auto v_sstream = std::stringstream(elements[1]);
			auto v = std::string{};

			auto v1_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v1_v.push_back(v);

			v_sstream = std::stringstream(elements[2]);
			auto v2_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v2_v.push_back(v);

			v_sstream = std::stringstream(elements[3]);
			auto v3_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v3_v.push_back(v);

			if (!require_texture_coordinates)
			{
				if (v1_v[1] == "") v1_v[1] = "0";
				if (v2_v[1] == "") v2_v[1] = "0";
				if (v3_v[1] == "") v3_v[1] = "0";
			}
			//

			auto v1 = Vector3<GLuint>(std::stoi(v1_v[0]), std::stoi(v1_v[1]), std::stoi(v1_v[2])),
				 v2 = Vector3<GLuint>(std::stoi(v2_v[0]), std::stoi(v2_v[1]), std::stoi(v2_v[2])),
				 v3 = Vector3<GLuint>(std::stoi(v3_v[0]), std::stoi(v3_v[1]), std::stoi(v3_v[2]));

			auto vec3_temp = Vector3<GLfloat>{};
			auto vec2_temp = Vector2<GLfloat>{};

			auto current_vertex_index = GLuint{};

			//v1
			current_vertex_index = v1.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v1.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v1.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;


			//v1

			//v2
			current_vertex_index = v2.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v2.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v2.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;
			//v2

			//v3
			current_vertex_index = v3.x - 1;
			indices_array.push_back(current_vertex_index);

			if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
			{
				vec2_temp = texture_coordinates_old[v3.y - 1];
				vec2_temp.y = 1.f - vec2_temp.y;
				if (current_vertex_index * 2 + 1 < texture_coordinates_array.size()) // TODO IF
				{
					texture_coordinates_array[current_vertex_index * 2] = vec2_temp.x;
					texture_coordinates_array[current_vertex_index * 2 + 1] = vec2_temp.y;
				}
			}

			vec3_temp = normals_old[v3.z - 1];
			if (current_vertex_index * 3 + 2 >= normals_array.size())
			{
				normals_array.resize(normals_array.size() * 3);
			}

			normals_array[current_vertex_index * 3] = vec3_temp.x;
			normals_array[current_vertex_index * 3 + 1] = vec3_temp.y;
			normals_array[current_vertex_index * 3 + 2] = vec3_temp.z;

			normals_count += 3;
			//v3

		}
		else
		{
			std::cout << "warning\n";
			continue;
		}

	}

	if (!require_texture_coordinates && texture_coordinates_array.empty())
	{
		texture_coordinates_array = { 0.f, 0.f };
	}

	normals_array.resize(normals_count);
	return Model(vertex_array, texture_coordinates_array, normals_array, indices_array, far_point_distance);
}

std::optional<Model> OBJLoader::loadOBJToModel(const std::string& file_name, bool require_texture_coordinates)
{
	auto content_optional = Utility::readFileIntoString(file_name);

	if (!content_optional.has_value())
	{
		return {};
	}

	bool initialized_new_vectors = false;

	auto& content = content_optional.value();

	auto vertex_array = std::vector<GLfloat>{};
	auto vertex_old = std::vector<Vertex>{};

	auto texture_coordinates_array = std::vector<GLfloat>{};
	auto texture_coordinates_old = std::vector<Vector2<GLfloat>>{};

	auto normals_array = std::vector<GLfloat>{};
	auto normals_old = std::vector<Vector3<GLfloat>>{};

	auto indices_array = std::vector<GLuint>{};

	auto line = std::string{};

	auto content_sstream = std::stringstream(content);

	auto faces_count = 0;

	auto far_point_distance = 0.f;

	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			auto temp = Vector3<GLfloat>(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3]));

			vertex_old.emplace_back(vertex_old.size(), temp);
		}
		else if (line.starts_with("vt "))
		{
			texture_coordinates_old.emplace_back(std::stof(elements[1]), std::stof(elements[2]));
		}
		else if (line.starts_with("vn "))
		{
			normals_old.emplace_back(std::stof(elements[1]), std::stof(elements[2]), std::stof(elements[3]));
		}
		else if (line.starts_with("f "))
		{
			faces_count++;
		}
		else
		{
			std::cout << "warning\n";
			continue;
		}
	}

	content_sstream = std::stringstream(content);

	auto normals_count = 0;
	while (std::getline(content_sstream, line, '\n'))
	{
		auto line_sstream = std::stringstream(line);
		auto elements = std::vector<std::string>{};

		auto element = std::string{};

		while (std::getline(line_sstream, element, ' '))
			elements.push_back(element);

		if (line.starts_with("v "))
		{
			continue;
		}
		else if (line.starts_with("vt "))
		{
			continue;
		}
		else if (line.starts_with("vn "))
		{
			continue;
		}
		else if (line.starts_with("f "))
		{
			if (!initialized_new_vectors)
			{
				texture_coordinates_array = std::vector<GLfloat>(texture_coordinates_old.size() * 2);
				normals_array = std::vector<GLfloat>(faces_count * 9);

				initialized_new_vectors = true;
			}

			auto v_sstream = std::stringstream(elements[1]);
			auto v = std::string{};

			auto v1_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v1_v.push_back(v);

			v_sstream = std::stringstream(elements[2]);
			auto v2_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v2_v.push_back(v);

			v_sstream = std::stringstream(elements[3]);
			auto v3_v = std::vector<std::string>{};
			while (std::getline(v_sstream, v, '/'))
				v3_v.push_back(v);

			if (!require_texture_coordinates)
			{
				if (v1_v[1] == "") v1_v[1] = "0";
				if (v2_v[1] == "") v2_v[1] = "0";
				if (v3_v[1] == "") v3_v[1] = "0";
			}
			//

			auto v1 = Vector3<GLuint>(std::stoi(v1_v[0]), std::stoi(v1_v[1]), std::stoi(v1_v[2])),
				v2 = Vector3<GLuint>(std::stoi(v2_v[0]), std::stoi(v2_v[1]), std::stoi(v2_v[2])),
				v3 = Vector3<GLuint>(std::stoi(v3_v[0]), std::stoi(v3_v[1]), std::stoi(v3_v[2]));

			auto current_vertex_index = GLuint{};

			//v1
			{
				current_vertex_index = v1.x - 1;
				auto& current_vertex = vertex_old[current_vertex_index];
				auto texture_index = v1.y - 1;
				auto normal_index = v1.z - 1;

				if (!current_vertex.isValid())
				{
					current_vertex.texture_index = texture_index;
					current_vertex.normal_index = normal_index;
					indices_array.push_back(current_vertex_index);
				}
				else
				{
					auto c = 0; //TODO
					while (c++ < 4096)
					{
						if (current_vertex.texture_index == texture_index && current_vertex.normal_index == normal_index)
						{
							indices_array.push_back(current_vertex.index);
							break;
						}
						else
						{
							auto duplicate_vertex_ref = current_vertex.duplicate_vertex;
							if (duplicate_vertex_ref.isValid())
							{
								current_vertex = duplicate_vertex_ref.ref();
							}
							else
							{
								auto duplicate_vertex_new = Vertex{ static_cast<GLuint>(vertex_old.size()), current_vertex.position };
								duplicate_vertex_new.texture_index = texture_index;
								duplicate_vertex_new.normal_index = normal_index;

								vertex_old.push_back(duplicate_vertex_new);
								indices_array.push_back(duplicate_vertex_new.index);

								break;
							}
						}
					}
					if (c >= 4096) std::cout << "ERROR\n";
				}
			}

			//v2
			{
				current_vertex_index = v2.x - 1;
				auto& current_vertex = vertex_old[current_vertex_index];
				auto texture_index = v2.y - 1;
				auto normal_index = v2.z - 1;

				if (!current_vertex.isValid())
				{
					current_vertex.texture_index = texture_index;
					current_vertex.normal_index = normal_index;
					indices_array.push_back(current_vertex_index);
				}
				else
				{
					auto c = 0; //TODO
					while (c++ < 4096)
					{
						if (current_vertex.texture_index == texture_index && current_vertex.normal_index == normal_index)
						{
							indices_array.push_back(current_vertex.index);
							break;
						}
						else
						{
							auto duplicate_vertex_ref = current_vertex.duplicate_vertex;
							if (duplicate_vertex_ref.isValid())
							{
								current_vertex = duplicate_vertex_ref.ref();
							}
							else
							{
								auto duplicate_vertex_new = Vertex{ static_cast<GLuint>(vertex_old.size()), current_vertex.position };
								duplicate_vertex_new.texture_index = texture_index;
								duplicate_vertex_new.normal_index = normal_index;

								vertex_old.push_back(duplicate_vertex_new);
								indices_array.push_back(duplicate_vertex_new.index);

								break;
							}
						}
					}
					if (c >= 4096) std::cout << "ERROR\n";
				}
			}

			//v3
			{
				current_vertex_index = v3.x - 1;
				auto& current_vertex = vertex_old[current_vertex_index];
				auto texture_index = v3.y - 1;
				auto normal_index = v3.z - 1;

				if (!current_vertex.isValid())
				{
					current_vertex.texture_index = texture_index;
					current_vertex.normal_index = normal_index;
					indices_array.push_back(current_vertex_index);
				}
				else
				{
					auto c = 0; //TODO
					while (c++ < 4096)
					{
						if (current_vertex.texture_index == texture_index && current_vertex.normal_index == normal_index)
						{
							indices_array.push_back(current_vertex.index);
							break;
						}
						else
						{
							auto duplicate_vertex_ref = current_vertex.duplicate_vertex;
							if (duplicate_vertex_ref.isValid())
							{
								current_vertex = duplicate_vertex_ref.ref();
							}
							else
							{
								auto duplicate_vertex_new = Vertex{ static_cast<GLuint>(vertex_old.size()), current_vertex.position };
								duplicate_vertex_new.texture_index = texture_index;
								duplicate_vertex_new.normal_index = normal_index;

								vertex_old.push_back(duplicate_vertex_new);
								indices_array.push_back(duplicate_vertex_new.index);

								break;
							}
						}
					}
					if (c >= 4096) std::cout << "ERROR\n";
				}

			}

		}
		else
		{
			std::cout << "warning\n";
			continue;
		}

	}

	for (auto& vertex : vertex_old)
	{
		if (!vertex.isValid())
		{
			vertex.texture_index = 0;
			vertex.normal_index = 0;
		}
	}

	auto vec3_temp = Vector3<GLfloat>{};
	auto vec2_temp = Vector2<GLfloat>{};

	for (auto i = 0; i < vertex_old.size(); i++)
	{
		auto& current_vertex = vertex_old[i];

		auto magnitude = current_vertex.position.magnitude();
			if (magnitude > far_point_distance) far_point_distance = magnitude;

		vertex_array.push_back(current_vertex.position.x);
		vertex_array.push_back(current_vertex.position.y);
		vertex_array.push_back(current_vertex.position.z);

		if (require_texture_coordinates || (!require_texture_coordinates && !texture_coordinates_old.empty()))
		{
			vec2_temp = texture_coordinates_old[current_vertex.texture_index];
			vec2_temp.y = 1.f - vec2_temp.y;
			if (i * 2 + 1 < texture_coordinates_array.size()) // TODO IF
			{
				texture_coordinates_array[i * 2] = vec2_temp.x;
				texture_coordinates_array[i * 2 + 1] = vec2_temp.y;
			}
		}

		vec3_temp = normals_old[current_vertex.normal_index];
		if (i * 3 + 2 >= normals_array.size())
		{
			normals_array.resize(normals_array.size() * 3);
		}

		normals_array[i * 3] = vec3_temp.x;
		normals_array[i * 3 + 1] = vec3_temp.y;
		normals_array[i * 3 + 2] = vec3_temp.z;

		normals_count += 3;

	}

	if (!require_texture_coordinates && texture_coordinates_array.empty())
	{
		texture_coordinates_array = { 0.f, 0.f };
	}

	//normals_array.resize(normals_count);

	//
	
	vertex_array.resize(vertex_array.size());
	texture_coordinates_array.resize(texture_coordinates_array.size());
	normals_array.resize(normals_count);
	indices_array.resize(indices_array.size());
	//

	return Model(vertex_array, texture_coordinates_array, normals_array, indices_array, far_point_distance);

} //TODO CHECK


