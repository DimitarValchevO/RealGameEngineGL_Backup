#ifndef ENTITY_RENDERER_H

#define ENTITY_RENDERER_H

#include "RenderEntity.h"
#include "EntityShader.h"

#include"Structs.h"

class EntityRenderer
{
private:

	ref_ptr<EntityShader> m_entity_shader;

protected:

public:

	EntityRenderer();
	~EntityRenderer();

	bool setup(EntityShader& shader);
	bool prepareProjectionMatrix(Matrix4<GLfloat>& matrix, bool start_shader);

	bool bindTexturedModel(const TexturedModel& textured_model);
	bool unbindTexturedModel(const TexturedModel& textured_model);
	bool prepareRenderEntity(const RenderEntity& render_entity);
	bool render(ArrayMap<TexturedModel, std::vector<RenderEntity>>& render_entities);

	bool switchShader(EntityShader& shader);
};

#endif // !ENTITY_RENDERER_H



