#include "SurfaceShader.h"

SurfaceShader::SurfaceShader() :
	ShaderProgram::ShaderProgram("Shaders/SurfaceVertexShader.glsl", "Shaders/SurfaceFragmentShader.glsl"),
	m_transformation_matrix_location(-1),
	m_projection_matrix_location(-1),
	m_view_matrix_location(-1),
	m_light_position_location(-1),
	m_light_color_location(-1),
	m_reflectivity_location(-1),
	m_shininess_location(-1),
	m_scale_down_location(-1),
	m_fog_color_location(-1)
{
}

SurfaceShader::~SurfaceShader()
{
}

bool SurfaceShader::loadTransformationMatrix(Matrix4<GLfloat>& matrix)
{
	loadMatrix(m_transformation_matrix_location, matrix);
	return true;
}

bool SurfaceShader::loadProjectionMatrix(Matrix4<GLfloat>& matrix)
{
	loadMatrix(m_projection_matrix_location, matrix);
	return true;
}

bool SurfaceShader::loadViewMatrix(const Camera& camera)
{
	auto matrix = Matrix4<GLfloat>{};
	matrix.setViewMatrix(camera.position, camera.rotation);

	loadMatrix(m_view_matrix_location, matrix);
	return true;
}

bool SurfaceShader::loadLight(const Light& light)
{
	loadVector(m_light_position_location, light.position);
	loadVector(m_light_color_location, light.color);

	return true;
}

bool SurfaceShader::loadFogColor(const Vector3<GLfloat>& color)
{
	loadVector(m_fog_color_location, color);

	return true;
}

bool SurfaceShader::loadTextureAttributes(const ModelTexture& texture)
{
	loadFloat(m_shininess_location, texture.shininess);
	loadFloat(m_reflectivity_location, texture.reflectivity);
	loadFloat(m_scale_down_location, texture.scale_down);
	//?need of transparency?
	return true;
}

bool SurfaceShader::bindAttributes()
{
	bindAttribute(0, "position");
	bindAttribute(1, "texture_coordinates");
	bindAttribute(2, "normal");

	return true;
}

bool SurfaceShader::getAllUniformLocations()
{
	m_transformation_matrix_location = getUniformLocation("transformation_matrix");
	m_projection_matrix_location = getUniformLocation("projection_matrix");
	m_view_matrix_location = getUniformLocation("view_matrix");

	m_light_position_location = getUniformLocation("light_position");
	m_light_color_location = getUniformLocation("light_color");

	m_shininess_location = getUniformLocation("shininess");
	m_reflectivity_location = getUniformLocation("reflectivity");
	m_scale_down_location = getUniformLocation("scale_down");
	m_fog_color_location = getUniformLocation("fog_color");

	return true;
}
