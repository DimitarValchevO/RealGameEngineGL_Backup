#include "ModelLoader.h"

#include "GL_INCLUDES.h"

#include "DisplayManagement.h"

GLuint ModelLoader::createVAO()
{
    auto vao_id = GLuint{ 0 };

    ::glGenVertexArrays(1, &vao_id);

    m_vao_vector.push_back(vao_id);

    ::glBindVertexArray(vao_id);
    
    return vao_id;
}

bool ModelLoader::storeDataInAttributeList(GLuint attributeNumber, GLsizei coordinate_size, const std::vector<GLfloat>& data)
{
    auto vbo_id = GLuint{ 0 };

    ::glGenBuffers(1, &vbo_id);

    m_vbo_vector.push_back(vbo_id);

    ::glBindBuffer(GL_ARRAY_BUFFER, vbo_id);
    
    //::glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(GLfloat), data.data(), GL_STATIC_DRAW);
    ::glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(GLfloat), data.data(), GL_DYNAMIC_DRAW);
    ::glVertexAttribPointer(attributeNumber, coordinate_size, GL_FLOAT, GL_FALSE, 0, nullptr);
    ::glBindBuffer(GL_ARRAY_BUFFER, 0);

    return true;
}

bool ModelLoader::unbindVAO()
{
    ::glBindVertexArray(0);

    return true;
}

bool ModelLoader::bindIndicesBuffer(const std::vector<GLuint>& indices)
{
    auto vbo_id = GLuint{ 0 };

    ::glGenBuffers(1, &vbo_id);

    m_vbo_vector.push_back(vbo_id);

    ::glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_id);

    //::glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);
    ::glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_DYNAMIC_DRAW);

    return true;
}

ModelLoader::ModelLoader()
{
}

ModelLoader::~ModelLoader()
{
}

RawModel ModelLoader::loadToVAO(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coordinates, const std::vector<GLfloat>& normals, const std::vector<GLuint>& indices)
{
    auto vao_id = createVAO();
    bindIndicesBuffer(indices);
    storeDataInAttributeList(0, 3, vertices);
    storeDataInAttributeList(1, 2, texture_coordinates);
    storeDataInAttributeList(2, 3, normals);
    unbindVAO();

    return RawModel(vao_id, indices.size());
}

RawModel ModelLoader::loadToVAO(const Model& model)
{
    auto vao_id = createVAO();
    bindIndicesBuffer(model.indices_array);
    storeDataInAttributeList(0, 3, model.vertex_array);
    storeDataInAttributeList(1, 2, model.texture_coordinates_array);
    storeDataInAttributeList(2, 3, model.normals_array);
    unbindVAO();

    return RawModel(vao_id, model.indices_array.size());
} //TODO

GLuint ModelLoader::loadTexture(const std::string& file_name)
{
    auto sdl_surface = ::IMG_Load(file_name.c_str());
    
    auto texture_id = GLuint{ 0 };

    ::glGenTextures(1, &texture_id);
    ::glBindTexture(GL_TEXTURE_2D, texture_id);

    ::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    ::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    ::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); //tiling
    ::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    //::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    //::glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    

    ::glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sdl_surface->w, sdl_surface->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, sdl_surface->pixels);

    m_texture_ids.push_back(texture_id);

    ::SDL_FreeSurface(sdl_surface);

    return texture_id;
}


bool ModelLoader::cleanup()
{
    ::glDeleteVertexArrays(m_vao_vector.size(), m_vao_vector.data());

    ::glDeleteBuffers(m_vbo_vector.size(), m_vbo_vector.data());

    ::glDeleteTextures(m_texture_ids.size(), m_texture_ids.data());

    return true;
}
