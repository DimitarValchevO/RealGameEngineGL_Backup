#include "TexturedModel.h"

bool operator==(const TexturedModel& l, const TexturedModel& r)
{
	return (l.model_texture.texture_id == r.model_texture.texture_id && l.raw_model.vao_id == r.raw_model.vao_id);
}

TexturedModel::TexturedModel(RawModel& raw_model, ModelTexture& model_texture) :
	raw_model(raw_model),
	model_texture(model_texture)
{
}
