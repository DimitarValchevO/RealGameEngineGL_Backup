#include "ShaderProgram.h"

#include "Utility.h"

std::optional<GLuint> ShaderProgram::loadShader(const std::string& file_name, GLenum type)
{
    auto shader_source_optional = Utility::readFileIntoString(file_name);

    if (!shader_source_optional.has_value())
    {
        return {};
    }

    auto shader_source_c_str = shader_source_optional.value().c_str();

    auto shader_id = ::glCreateShader(type);
    ::glShaderSource(shader_id, 1, &shader_source_c_str, 0);
    ::glCompileShader(shader_id);
    
    auto compile_status = GLint{};

    ::glGetShaderiv(shader_id, GL_COMPILE_STATUS, &compile_status);

    if (compile_status == GL_FALSE)
    {
        return  {};
    }

    return shader_id;
}

bool ShaderProgram::bindAttribute(GLuint attribute, const std::string& variable_name)
{
    ::glBindAttribLocation(m_program_id, attribute, variable_name.c_str());

    return true;
}

GLint ShaderProgram::getUniformLocation(const std::string& uniform_name)
{
    return ::glGetUniformLocation(m_program_id, uniform_name.c_str());
}

bool ShaderProgram::loadFloat(GLint location, GLfloat value)
{
    ::glUniform1f(location, value);
    return true;
}

bool ShaderProgram::loadVector(GLint location, const Vector3<GLfloat>& value)
{
    ::glUniform3f(location, value.x, value.y, value.z);
    return true;
}

bool ShaderProgram::loadBoolean(GLint location, bool value)
{
    auto fvalue = static_cast<GLfloat>((value) ? 1.f : 0.f);
    ::glUniform1f(location, fvalue);
    return true;
}

bool ShaderProgram::loadMatrix(GLint location, Matrix4<GLfloat>& value)
{
    ::glUniformMatrix4fv(location, 1, GL_FALSE, value.getDataPointer());
    return true;
}

bool ShaderProgram::bindAttributes()
{
    return true;
}

bool ShaderProgram::getAllUniformLocations()
{
    return true;
}

ShaderProgram::ShaderProgram(const std::string& vertex_file_name, const std::string& fragment_file_name) :
    m_vertex_file_name(vertex_file_name), 
    m_fragment_file_name(fragment_file_name), 
    m_vertex_shader_id(-1), 
    m_fragment_shader_id(-1), 
    m_program_id(-1)
{
    //!TODO cant do virtual here
   
}

ShaderProgram::~ShaderProgram()
{
}

bool ShaderProgram::setupProgram()
{
    auto vertex_shader_id_optional = loadShader(m_vertex_file_name, GL_VERTEX_SHADER);
    if (!vertex_shader_id_optional.has_value())
        return false;

    m_vertex_shader_id = vertex_shader_id_optional.value();

    auto fragment_shader_id_optional = loadShader(m_fragment_file_name, GL_FRAGMENT_SHADER);
    if (!fragment_shader_id_optional.has_value())
        return false;

    m_fragment_shader_id = fragment_shader_id_optional.value();

    m_program_id = ::glCreateProgram();

    ::glAttachShader(m_program_id, m_vertex_shader_id);
    ::glAttachShader(m_program_id, m_fragment_shader_id);
    this->bindAttributes();
    ::glLinkProgram(m_program_id);
    ::glValidateProgram(m_program_id);
    this->getAllUniformLocations();
    return true;
}

bool ShaderProgram::startProgram()
{
    ::glUseProgram(m_program_id);

    return true;
}

bool ShaderProgram::stopProgram()
{
    ::glUseProgram(0);

    return true;
}

bool ShaderProgram::cleanup()
{
    stopProgram(); //TODO

    ::glDetachShader(m_program_id, m_vertex_shader_id);
    ::glDetachShader(m_program_id, m_fragment_shader_id);
    ::glDeleteShader(m_vertex_shader_id);
    ::glDeleteShader(m_fragment_shader_id);
    ::glDeleteProgram(m_program_id);

    return true;
}
