#ifndef SURFACE_RENDERER_H

#define SURFACE_RENDERER_H

#include "RenderEntity.h"
#include "SurfaceShader.h"

#include "Surface.h"

#include"Structs.h"

class SurfaceRenderer
{
private:

	ref_ptr<SurfaceShader> m_surface_shader;

protected:

public:

	SurfaceRenderer();
	~SurfaceRenderer();

	bool setup(SurfaceShader& shader);
	bool prepareProjectionMatrix(Matrix4<GLfloat>& matrix, bool start_shader);

	bool bindSurface(const Surface& surface);
	bool unbindSurface(const Surface& surface);
	bool prepareSurface(const Surface& surface);
	bool render(const std::vector<Surface>& surfaces);

	bool switchShader(SurfaceShader& shader);
};

#endif // !SURFACE_RENDERER_H



