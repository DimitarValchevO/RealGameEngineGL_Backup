#ifndef SHADER_PROGRAM_H

#define SHADER_PROGRAM_H

#include "GL_INCLUDES.h"

#include<string>
#include<optional>

#include "Vector3.h"
#include "Matrix4.h"

class ShaderProgram
{
private:

	GLuint m_program_id;
	GLuint m_vertex_shader_id;
	GLuint m_fragment_shader_id;

	static std::optional<GLuint> loadShader(const std::string& file_name, GLenum type);

	std::string m_vertex_file_name;
	std::string m_fragment_file_name;

protected:

	bool bindAttribute(GLuint attribute, const std::string& variable_name);
	GLint getUniformLocation(const std::string& uniform_name);
	bool loadFloat(GLint location, GLfloat value);
	bool loadVector(GLint location, const Vector3<GLfloat>& value);
	bool loadBoolean(GLint location, bool value);
	bool loadMatrix(GLint location, Matrix4<GLfloat>& value); //TODO

	virtual bool bindAttributes() = 0;
	virtual bool getAllUniformLocations() = 0;

public:

	ShaderProgram(const std::string& vertex_file_name, const std::string& fragment_file_name);
	~ShaderProgram();

	bool setupProgram();
	bool startProgram();
	bool stopProgram();
	bool cleanup();

};

#endif // !SHADER_PROGRAM_H


