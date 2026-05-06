#include "MasterRenderer.h"

MasterRenderer::MasterRenderer() : 
	m_entity_shader(),
	m_entity_renderer(),
	m_render_entities(),
	m_projection_matrix(),
	m_surface_shader(),
	m_surface_renderer()
{
}

MasterRenderer::~MasterRenderer()
{
}

bool MasterRenderer::setup(GLfloat aspect_ratio)
{
	setupBackFaceCulling(true);

	m_entity_shader = std::make_unique<EntityShader>();
	m_entity_shader->setupProgram();

	m_entity_renderer = std::make_unique<EntityRenderer>();
	m_entity_renderer->setup(*m_entity_shader);

	m_surface_shader = std::make_unique<SurfaceShader>();
	m_surface_shader->setupProgram();

	m_surface_renderer = std::make_unique<SurfaceRenderer>();
	m_surface_renderer->setup(*m_surface_shader);

	prepareProjectionMatrix(aspect_ratio);
	m_entity_renderer->prepareProjectionMatrix(*m_projection_matrix, true);
	m_surface_renderer->prepareProjectionMatrix(*m_projection_matrix, true);

	prepare(); //TODO

	return true;
}

bool MasterRenderer::prepareProjectionMatrix(GLfloat aspect_ratio)
{
	m_projection_matrix = std::make_unique<Matrix4<GLfloat>>();
	m_projection_matrix->setProjectionMatrix(aspect_ratio, FOV, NEAR_PLANE, FAR_PLANE);

	return true;
}

bool MasterRenderer::setupRenderEntity(const RenderEntity& render_entity)
{
	auto& textured_model = render_entity.textured_model;

	if (!m_render_entities.containsKey(textured_model))
	{
		m_render_entities.insert(textured_model, std::vector<RenderEntity>());
	}

	m_render_entities[textured_model].emplace_back(render_entity);

	return true;
}

bool MasterRenderer::setupSurface(const Surface& surface)
{
	m_surfaces.emplace_back(surface);

	return true;
}

bool MasterRenderer::setupBackFaceCulling(bool flag)
{
	if (flag)
	{
		::glEnable(GL_CULL_FACE);
		::glCullFace(GL_BACK);
	}
	else
	{
		::glDisable(GL_CULL_FACE);
	}

	return true;
}

bool MasterRenderer::prepare()
{
	::glEnable(GL_DEPTH_TEST);
	::glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	::glClearColor(SKY_COLOR.x, SKY_COLOR.y, SKY_COLOR.z, 1.f);

	return true;
}

bool MasterRenderer::render(const Light& light, const Camera& camera)
{
	prepare();

	m_entity_shader->startProgram();
	m_entity_shader->loadFogColor(SKY_COLOR);
	m_entity_shader->loadLight(light);
	m_entity_shader->loadViewMatrix(camera);
	m_entity_renderer->render(m_render_entities);
	m_entity_shader->stopProgram();
	m_render_entities.clear();

	m_surface_shader->startProgram();
	m_surface_shader->loadFogColor(SKY_COLOR);
	m_surface_shader->loadLight(light);
	m_surface_shader->loadViewMatrix(camera);
	m_surface_renderer->render(m_surfaces);
	m_surface_shader->stopProgram();
	m_surfaces.clear();

	return true;
}

bool MasterRenderer::cleanup()
{
	m_entity_shader->cleanup();
	m_surface_shader->cleanup();
	return true;
}
