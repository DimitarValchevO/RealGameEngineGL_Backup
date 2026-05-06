#include "RawModel.h"

bool operator==(const RawModel& l, const RawModel& r)
{
	return l.vao_id == r.vao_id;
}

RawModel::RawModel(GLuint vao_id, GLuint vertex_count) :
	vao_id(vao_id), 
	vertex_count(vertex_count)
{
}
