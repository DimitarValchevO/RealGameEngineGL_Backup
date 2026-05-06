#include "EntityShader.h"

EntityShader::EntityShader() :
	ShaderProgram::ShaderProgram("Shaders/VertexShader.glsl", "Shaders/FragmentShader.glsl"),
	m_transformation_matrix_location(-1),
	m_projection_matrix_location(-1),
	m_view_matrix_location(-1),
	m_light_position_location(-1),
	m_light_color_location(-1),
	m_reflectivity_location(-1),
	m_scale_down_location(-1),
	m_shininess_location(-1),
	m_transparent_location(-1),
	m_fog_color_location(-1)
{
}

EntityShader::~EntityShader()
{
}

bool EntityShader::loadTransformationMatrix(Matrix4<GLfloat>& matrix)
{
	loadMatrix(m_transformation_matrix_location, matrix);
	return true;
}

bool EntityShader::loadProjectionMatrix(Matrix4<GLfloat>& matrix)
{
	loadMatrix(m_projection_matrix_location, matrix);
	return true;
}

bool EntityShader::loadViewMatrix(const Camera& camera)
{
	auto matrix = Matrix4<GLfloat>{};
	matrix.setViewMatrix(camera.position, camera.rotation);

	loadMatrix(m_view_matrix_location, matrix);
	return true;
}

bool EntityShader::loadLight(const Light& light)
{
	loadVector(m_light_position_location, light.position);
	loadVector(m_light_color_location, light.color);

	return true;
}

bool EntityShader::loadFogColor(const Vector3<GLfloat>& color)
{
	loadVector(m_fog_color_location, color);

	return true;
}

bool EntityShader::loadTextureAttributes(const ModelTexture& texture)
{
	loadFloat(m_shininess_location, texture.shininess);
	loadFloat(m_reflectivity_location, texture.reflectivity);
	loadFloat(m_scale_down_location, texture.scale_down);
	loadBoolean(m_transparent_location, texture.transparent);
	loadBoolean(m_fake_normals_location, texture.fake_normals);

	return true;
}

bool EntityShader::bindAttributes() 
{
	bindAttribute(0, "position");
	bindAttribute(1, "texture_coordinates");
	bindAttribute(2, "normal");

	return true;
}

bool EntityShader::getAllUniformLocations()
{
	m_transformation_matrix_location = getUniformLocation("transformation_matrix");
	m_projection_matrix_location = getUniformLocation("projection_matrix");
	m_view_matrix_location = getUniformLocation("view_matrix");

	m_light_position_location = getUniformLocation("light_position");
	m_light_color_location = getUniformLocation("light_color");

	m_shininess_location = getUniformLocation("shininess");
	m_reflectivity_location = getUniformLocation("reflectivity");
	m_scale_down_location = getUniformLocation("scale_down");
	m_transparent_location = getUniformLocation("transparent");
	m_fake_normals_location = getUniformLocation("fake_normals");
	m_fog_color_location = getUniformLocation("fog_color");

	return true;
}
