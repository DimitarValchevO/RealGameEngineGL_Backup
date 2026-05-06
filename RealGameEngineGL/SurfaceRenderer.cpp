#include "SurfaceRenderer.h"

#include "GL_INCLUDES.h"

#include "DisplayManagement.h"

SurfaceRenderer::SurfaceRenderer() :
	m_surface_shader()
{
}

SurfaceRenderer::~SurfaceRenderer()
{
}

bool SurfaceRenderer::setup(SurfaceShader& shader) //
{
	m_surface_shader.set(shader);
	return true;
}

bool SurfaceRenderer::prepareProjectionMatrix(Matrix4<GLfloat>& matrix, bool start_shader) //
{

	if (start_shader)
		m_surface_shader.ref().startProgram();
	m_surface_shader.ref().loadProjectionMatrix(matrix);
	if (start_shader)
		m_surface_shader.ref().stopProgram();

	return true;
}


bool SurfaceRenderer::bindSurface(const Surface& surface) //
{
	::glBindVertexArray(surface.raw_model.vao_id);
	::glEnableVertexAttribArray(0);
	::glEnableVertexAttribArray(1);
	::glEnableVertexAttribArray(2);

	m_surface_shader.ref().loadTextureAttributes(surface.model_texture);
	::glActiveTexture(GL_TEXTURE0);
	::glBindTexture(GL_TEXTURE_2D, surface.model_texture.texture_id);

	return true;
}

bool SurfaceRenderer::unbindSurface(const Surface& surface) //
{
	::glDisableVertexAttribArray(0);
	::glDisableVertexAttribArray(1);
	::glDisableVertexAttribArray(2);
	::glBindVertexArray(0);

	return true;
}

bool SurfaceRenderer::prepareSurface(const Surface& surface) //
{
	auto transformation_matrix = Matrix4<GLfloat>{};
	transformation_matrix.setTransformationMatrix(Vector3<GLfloat>(surface.area_rectangle.x, 0.f, surface.area_rectangle.y), Vector3<GLfloat>(0.f, 0.f, 0.f), Vector3<GLfloat>(1.f, 1.f, 1.f)); //???
	m_surface_shader.ref().loadTransformationMatrix(transformation_matrix);

	return true;
}

bool SurfaceRenderer::render(const std::vector<Surface>& surfaces)
{
	for (auto& surface : surfaces)
	{
		bindSurface(surface);

		prepareSurface(surface);
		::glDrawElements(GL_TRIANGLES, surface.raw_model.vertex_count, GL_UNSIGNED_INT, nullptr);
		
		unbindSurface(surface);
	}
	return true;
}


bool SurfaceRenderer::switchShader(SurfaceShader& shader) //
{
	m_surface_shader.set(shader);
	return true;
}
