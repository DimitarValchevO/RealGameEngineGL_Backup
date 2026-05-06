#ifndef ENTITY_SHADER_H

#define ENTITY_SHADER_H

#include "ShaderProgram.h"
#include "Camera.h"
#include "Light.h"
#include "ModelTexture.h"

class EntityShader : public ShaderProgram
{
private:

	GLint m_transformation_matrix_location;
	GLint m_projection_matrix_location;
	GLint m_view_matrix_location;

	GLint m_light_position_location;
	GLint m_light_color_location;

	GLint m_shininess_location;
	GLint m_reflectivity_location;
	GLint m_scale_down_location;
	GLint m_transparent_location;
	GLint m_fake_normals_location;
	GLint m_fog_color_location;

protected:

	bool bindAttributes() override;
	bool getAllUniformLocations() override;

public:

	EntityShader();
	~EntityShader();

	bool loadTransformationMatrix(Matrix4<GLfloat>& matrix); //TODO
	bool loadProjectionMatrix(Matrix4<GLfloat>& matrix);
	bool loadViewMatrix(const Camera& camera);

	bool loadLight(const Light& light);
	bool loadFogColor(const Vector3<GLfloat>& color);
	bool loadTextureAttributes(const ModelTexture& texture);

};

#endif // !ENTITY_SHADER_H


