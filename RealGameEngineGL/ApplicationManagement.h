#ifndef APPLICATION_MANAGEMENT_H

#define APPLICATION_MANAGEMENT_H

#include "GL_INCLUDES.h"

#include<string>
#include<memory>

#include "ModelLoader.h"
#include "EntityRenderer.h"
#include "ShaderProgram.h"
#include "EntityShader.h"

#include "RawModel.h"
#include "ModelTexture.h"
#include "TexturedModel.h"
#include "Camera.h"
#include "Light.h"

#include"MasterRenderer.h"

class ApplicationManagement
{
private:

	std::unique_ptr<ModelLoader> m_model_loader;

	std::unique_ptr<RawModel> m_raw_model_tree;
	std::unique_ptr<RawModel> m_raw_model_grass;
	std::unique_ptr<ModelTexture> m_model_texture_tree;
	std::unique_ptr<ModelTexture> m_surface_texture;
	std::unique_ptr<ModelTexture> m_model_texture_grass;
	std::unique_ptr<TexturedModel> m_textured_model_tree;
	std::unique_ptr<TexturedModel> m_textured_model_grass;
	std::vector<RenderEntity> m_render_entities;
	std::unique_ptr<Camera> m_camera;
	std::unique_ptr<Light> m_light;
	std::vector<Surface> m_surfaces;

	std::unique_ptr<MasterRenderer> m_master_renderer;

protected:

public:

	ApplicationManagement();
	~ApplicationManagement();

	static ApplicationManagement* get();
	
	bool setup();
	bool update();
	bool cleanup();
};

#endif // !APPLICATION_MANAGEMENT_H



