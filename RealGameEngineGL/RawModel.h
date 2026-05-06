#ifndef RAW_MODEL_H

#define RAW_MODEL_H

#include "GL_INCLUDES.h"

#include<functional>

struct RawModel
{
	GLuint vao_id;
	GLuint vertex_count;

	RawModel(GLuint vao_id, GLuint vertex_count);

	friend bool operator==(const RawModel& l, const RawModel& r);
};
//https://stackoverflow.com/questions/59060054/implement-hash-for-custom-class-c
template<> struct std::hash<RawModel>
{
	std::size_t operator()(const RawModel& raw_model) const noexcept
	{
		return std::hash<GLuint>{}(raw_model.vao_id);
	}
};

#endif // !RAW_MODEL_H

