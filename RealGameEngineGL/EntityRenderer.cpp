#include "EntityRenderer.h"

#include "GL_INCLUDES.h"

#include "DisplayManagement.h"

#include "MasterRenderer.h"

EntityRenderer::EntityRenderer() :
	m_entity_shader()
{
}

EntityRenderer::~EntityRenderer()
{
}

bool EntityRenderer::setup(EntityShader& shader)
{
	m_entity_shader.set(shader);
	return true;
}

bool EntityRenderer::prepareProjectionMatrix(Matrix4<GLfloat>& matrix, bool start_shader)
{

	if (start_shader)
		m_entity_shader.ref().startProgram();
	m_entity_shader.ref().loadProjectionMatrix(matrix);
	if (start_shader)
		m_entity_shader.ref().stopProgram();

	return true;
}


bool EntityRenderer::bindTexturedModel(const TexturedModel& textured_model)
{
	::glBindVertexArray(textured_model.raw_model.vao_id);
	::glEnableVertexAttribArray(0);
	::glEnableVertexAttribArray(1);
	::glEnableVertexAttribArray(2);

	if (textured_model.model_texture.transparent)
	{
		MasterRenderer::setupBackFaceCulling(false);
	}

	m_entity_shader.ref().loadTextureAttributes(textured_model.model_texture);
	::glActiveTexture(GL_TEXTURE0);
	::glBindTexture(GL_TEXTURE_2D, textured_model.model_texture.texture_id);

	return true;
}

bool EntityRenderer::unbindTexturedModel(const TexturedModel& textured_model)
{
	MasterRenderer::setupBackFaceCulling(true); //TODO
	::glDisableVertexAttribArray(0);
	::glDisableVertexAttribArray(1);
	::glDisableVertexAttribArray(2);
	::glBindVertexArray(0);

	return true;
}

bool EntityRenderer::prepareRenderEntity(const RenderEntity& render_entity)
{
	auto transformation_matrix = Matrix4<GLfloat>{};
	transformation_matrix.setTransformationMatrix(render_entity.position, render_entity.rotation, render_entity.scale); //???
	m_entity_shader.ref().loadTransformationMatrix(transformation_matrix);

	return true;
}

bool EntityRenderer::render(ArrayMap<TexturedModel, std::vector<RenderEntity>>& render_entities)
{
	for (auto& textured_model : render_entities.getKeys())
	{
		bindTexturedModel(textured_model);

		auto& current_render_entities = render_entities[textured_model]; //TODO

		for (auto& render_entity : current_render_entities)
		{
			prepareRenderEntity(render_entity);
			::glDrawElements(GL_TRIANGLES, render_entity.textured_model.raw_model.vertex_count, GL_UNSIGNED_INT, nullptr);
		}

		unbindTexturedModel(textured_model);
	}
	return true;
}


bool EntityRenderer::switchShader(EntityShader& shader)
{
	m_entity_shader.set(shader);
	return true;
}
