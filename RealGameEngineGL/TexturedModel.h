#ifndef TEXTURED_MODEL_H

#define TEXTURED_MODEL_H

#include "GL_INCLUDES.h"

#include "RawModel.h"
#include "ModelTexture.h"

#include<functional>
#include<string>

struct TexturedModel
{
	RawModel& raw_model;
	ModelTexture& model_texture;

	//TexturedModel(const RawModel& raw_model, const ModelTexture& model_texture);
	TexturedModel(RawModel& raw_model, ModelTexture& model_texture);

	friend bool operator==(const TexturedModel& l, const TexturedModel& r);

};

template<> struct std::hash<TexturedModel>
{
	std::size_t operator()(const TexturedModel& textured_model) const noexcept
	{
		return std::hash<std::string>{}(std::to_string(textured_model.model_texture.texture_id) + '|' + std::to_string(textured_model.raw_model.vao_id));
	}
};

#endif // !TEXTURED_MODEL_H

