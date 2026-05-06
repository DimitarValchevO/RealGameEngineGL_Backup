#ifndef MASTER_RENDERER_H

#define MASTER_RENDERER_H

#include "EntityRenderer.h"
#include "EntityShader.h"
#include "SurfaceRenderer.h"
#include "SurfaceShader.h"
#include "Structs.h"

class MasterRenderer
{
private:

	const GLfloat FOV = 70;
	const GLfloat NEAR_PLANE = 0.1f;
	const GLfloat FAR_PLANE =
		//1000.f;
		//10000.f;
		5000.f;

	const Vector3<GLfloat> SKY_COLOR = Vector3<GLfloat>{ 0.52f, 0.80f, 0.92f };

	std::unique_ptr<EntityShader> m_entity_shader;
	std::unique_ptr<EntityRenderer> m_entity_renderer;

	std::unique_ptr<SurfaceShader> m_surface_shader;
	std::unique_ptr<SurfaceRenderer> m_surface_renderer;

	std::unique_ptr<Matrix4<GLfloat>> m_projection_matrix;
	
	ArrayMap<TexturedModel, std::vector<RenderEntity>> m_render_entities;
	std::vector<Surface> m_surfaces;

protected:

public:

	MasterRenderer();
	~MasterRenderer();

	bool setup(GLfloat aspect_ratio);
	bool prepareProjectionMatrix(GLfloat aspect_ratio);
	bool setupRenderEntity(const RenderEntity& render_entity);
	bool setupSurface(const Surface& surface);

	static bool setupBackFaceCulling(bool flag);

	bool prepare();
	bool render(const Light& light, const Camera& camera);
	bool cleanup();

	
};

#endif // !RENDERER_H



