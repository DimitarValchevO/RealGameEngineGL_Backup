#include "ApplicationManagement.h"

#include "DisplayManagement.h"
#include "InputSystem.h"
#include "OBJLoader.h"

#include<iostream>

ApplicationManagement::ApplicationManagement() : 
	m_render_entities(), 
	m_model_loader(),
	m_model_texture_tree(),
	m_surface_texture(),
	m_model_texture_grass(),
	m_raw_model_tree(),
	m_raw_model_grass(),
	m_textured_model_tree(),
	m_textured_model_grass(),
	m_camera(), 
	m_light(),
	m_master_renderer(),
	m_surfaces()
{
}

ApplicationManagement::~ApplicationManagement()
{
}

ApplicationManagement* ApplicationManagement::get()
{
	static auto instance = ApplicationManagement{};
	return &instance;
}

bool ApplicationManagement::setup()
{
	m_model_loader = std::make_unique<ModelLoader>();
	m_raw_model_tree = std::make_unique<RawModel>(m_model_loader->loadToVAO(OBJLoader::loadOBJToModel("Resources/tree.obj").value()));
	m_raw_model_grass = std::make_unique<RawModel>(m_model_loader->loadToVAO(OBJLoader::loadOBJToModel("Resources/grass.obj").value()));
	m_model_texture_tree = std::make_unique<ModelTexture>(m_model_loader->loadTexture("Resources/tree.png"),  1.f, 10.f);
	m_model_texture_grass = std::make_unique<ModelTexture>(m_model_loader->loadTexture("Resources/grass.png"), 1.f, 10.f, 1.f, true);
	m_textured_model_tree = std::make_unique<TexturedModel>(*m_raw_model_tree, *m_model_texture_tree);
	m_textured_model_grass = std::make_unique<TexturedModel>(*m_raw_model_grass, *m_model_texture_grass);
	
	m_render_entities.emplace_back(*m_textured_model_tree, Vector3<GLfloat>(0.f, 0.f, 0.f), Vector3<GLfloat>(0.f, 0.f, 0.f), Vector3<GLfloat>(3.f, 3.f, 3.f));
	for (auto i = 0; i < 2500; i++)
	{
		auto position = Vector3<GLfloat>(Utility::random_float(-250.f, 250.f), 0.f, Utility::random_float(-250.f, 250.f));
		auto rotation = Vector3<GLfloat>(0.f, Math::radians<GLfloat>(Utility::random_int(0, 180)), 0.f);
		m_render_entities.emplace_back(*m_textured_model_tree, position, rotation, Vector3<GLfloat>(2.f, 2.f, 2.f));
	}
	for (auto i = 0; i < 50000; i++)
	{
		auto position = Vector3<GLfloat>(Utility::random_float(-50.f, 50.f), 0.f, Utility::random_float(-50.f, 50.f));
		auto rotation = Vector3<GLfloat>(0.f, Math::radians<GLfloat>(Utility::random_int(0, 180)), 0.f);
		m_render_entities.emplace_back(*m_textured_model_grass, position, rotation, Vector3<GLfloat>(1.f, 1.f, 1.f));
	}

	m_surface_texture = std::make_unique<ModelTexture>(m_model_loader->loadTexture("Resources/grass-t.png"));
	m_surface_texture->scale_down = 120.f;
	m_surfaces.emplace_back(0.f, 0.f, *m_model_loader, *m_surface_texture);
	m_surfaces.emplace_back(-1.f, 0.f, *m_model_loader, *m_surface_texture);
	m_surfaces.emplace_back(0.f, -1.f, *m_model_loader, *m_surface_texture);
	m_surfaces.emplace_back(-1.f, -1.f, *m_model_loader, *m_surface_texture);



	m_camera = std::make_unique<Camera>();
	m_camera->move(Vector3<GLfloat>(0.f, 5.f, 0.f));
	m_light = std::make_unique<Light>(Vector3<GLfloat>(0.f, 1000.f, 0.f), Vector3<GLfloat>(1.f, 1.f, 1.f));
	//m_light = std::make_unique<Light>(Vector3<GLfloat>(0.f, 200000.f, 0.f), Vector3<GLfloat>(1.f, 1.f, 1.f));

	auto aspect_ratio = GLfloat{ static_cast<GLfloat>(DisplayManagement::get()->DISPLAY_INFO.width) / static_cast<GLfloat>(DisplayManagement::get()->DISPLAY_INFO.height) };

	m_master_renderer = std::make_unique<MasterRenderer>();
	m_master_renderer->setup(aspect_ratio);

	return true;
}

bool ApplicationManagement::update()
{	
	//Game logic
	auto const speed = 0.1f;

	if (InputSystem::get()->isKeyDown(SDLK_w))
	{
		m_camera->move(Vector3<GLfloat>(0.f, speed, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_s))
	{
		m_camera->move(Vector3<GLfloat>(0.f, -speed, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_a))
	{
		m_camera->move(Vector3<GLfloat>(-speed, 0.f, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_d))
	{
		m_camera->move(Vector3<GLfloat>(speed, 0.f, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_o))
	{
		m_camera->move(Vector3<GLfloat>(0.0f, 0.f, -speed));
	}
	if (InputSystem::get()->isKeyDown(SDLK_p))
	{
		m_camera->move(Vector3<GLfloat>(0.0f, 0.f, speed));
	}

	if (InputSystem::get()->isKeyDown(SDLK_KP_4))
	{
		m_camera->rotate(Vector3<GLfloat>(0.f, 0.02f, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_KP_6))
	{
		m_camera->rotate(Vector3<GLfloat>(0.f, -0.02f, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_KP_2))
	{
		m_camera->rotate(Vector3<GLfloat>(-0.02f, 0.f, 0.f));
	}
	if (InputSystem::get()->isKeyDown(SDLK_KP_8))
	{
		m_camera->rotate(Vector3<GLfloat>(0.02f, 0.f, 0.f));
	}

	if (InputSystem::get()->isKeyDown(SDLK_m))
	{
		for (auto& s : m_surfaces)
		{
			s.model_texture.scale_down *= 1.01f;
		}
	}
	if (InputSystem::get()->isKeyDown(SDLK_n))
	{
		for (auto& s : m_surfaces)
		{
			s.model_texture.scale_down *= 0.99f;
		}
	}

	//!Game logic
	
	if (!DisplayManagement::get()->DISPLAY_INFO.resized.empty())
	{
		auto aspect_ratio = GLfloat{ static_cast<GLfloat>(DisplayManagement::get()->DISPLAY_INFO.width) / static_cast<GLfloat>(DisplayManagement::get()->DISPLAY_INFO.height) };

		//m_master_renderer->prepareProjectionMatrix(aspect_ratio, true);

		DisplayManagement::get()->DISPLAY_INFO.resized.pop();
	}

	for (auto& e : m_render_entities)
	{
		m_master_renderer->setupRenderEntity(e);
	}
	for (auto& s : m_surfaces)
	{
		m_master_renderer->setupSurface(s);
	}
	m_master_renderer->render(*m_light, *m_camera);

	return true;
}

bool ApplicationManagement::cleanup()
{
	m_model_loader->cleanup();
	m_master_renderer->cleanup();
	
	return true;
}
