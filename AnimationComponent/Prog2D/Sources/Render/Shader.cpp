#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>

/// -----------------------------------------------

CShader::CShader(const char* _sVertexPath, const char* _sFragmentPath)
{
  std::ifstream sVertexShaderFile(_sVertexPath, std::ios::in);
  std::string sLineStr;
  std::string sVertexShaderSourceStr;
  while (std::getline(sVertexShaderFile, sLineStr))
  {
    sVertexShaderSourceStr += sLineStr;
    sVertexShaderSourceStr.push_back('\n');
  }
  const char* sVertexShaderSource = sVertexShaderSourceStr.c_str();

  sVertexShaderFile.close();

  unsigned int uVertexShaderID;
  uVertexShaderID = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(uVertexShaderID, 1, &sVertexShaderSource, NULL);
  glCompileShader(uVertexShaderID);

  {
    int  success;
    char infoLog[512];
    glGetShaderiv(uVertexShaderID, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      glGetShaderInfoLog(uVertexShaderID, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
  }

  std::ifstream sFragmentShaderFile(_sFragmentPath, std::ios::in);
  sLineStr.clear();
  std::string sFragmentShaderSourceStr;
  while (std::getline(sFragmentShaderFile, sLineStr))
  {
    sFragmentShaderSourceStr += sLineStr;
    sFragmentShaderSourceStr.push_back('\n');
  }
  const char* sFragmentShaderSource = sFragmentShaderSourceStr.c_str();

  sFragmentShaderFile.close();

  unsigned int uFragmentShaderID;
  uFragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

  glShaderSource(uFragmentShaderID, 1, &sFragmentShaderSource, NULL);
  glCompileShader(uFragmentShaderID);

  {
    int  success;
    char infoLog[512];
    glGetShaderiv(uFragmentShaderID, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      glGetShaderInfoLog(uFragmentShaderID, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
  }

  m_uGLID = glCreateProgram();

  glAttachShader(m_uGLID, uVertexShaderID);
  glAttachShader(m_uGLID, uFragmentShaderID);
  glLinkProgram(m_uGLID);
  {
    int  success;
    char infoLog[512];
    glGetProgramiv(m_uGLID, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramInfoLog(m_uGLID, 512, NULL, infoLog);
      std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
    }
  }

  glDeleteShader(uFragmentShaderID);
  glDeleteShader(uVertexShaderID);
}

/// -----------------------------------------------

CShader::~CShader()
{
  glDeleteProgram(m_uGLID);
}

/// -----------------------------------------------

void CShader::Use()
{
  glUseProgram(m_uGLID);
}

/// -----------------------------------------------

void CShader::SetBool(const std::string& _sName, bool _bValue) const
{
  glUniform1i(glGetUniformLocation(m_uGLID, _sName.c_str()), (int)_bValue);
}

/// -----------------------------------------------

void CShader::SetInt(const std::string& _sName, int _iValue) const
{
  glUniform1i(glGetUniformLocation(m_uGLID, _sName.c_str()), _iValue);
}

/// -----------------------------------------------

void CShader::SetFloat(const std::string& _sName, float _fValue) const
{
  glUniform1f(glGetUniformLocation(m_uGLID, _sName.c_str()), _fValue);
}

/// -----------------------------------------------

void CShader::SetVec2(const std::string& _sName, float _x, float _y) const
{
  glUniform2f(glGetUniformLocation(m_uGLID, _sName.c_str()), _x, _y);
}

/// -----------------------------------------------

void CShader::SetVec3(const std::string& _sName, float _x, float _y, float _z) const
{
  glUniform3f(glGetUniformLocation(m_uGLID, _sName.c_str()), _x, _y, _z);
}

/// -----------------------------------------------

void CShader::SetVec4(const std::string& _sName, float _x, float _y, float _z, float _w) const
{
  glUniform4f(glGetUniformLocation(m_uGLID, _sName.c_str()), _x, _y, _z, _w);
}

/// -----------------------------------------------

void CShader::SetMatrix(const std::string& _sName, const glm::mat4& _mMatrix) const
{
  glUniformMatrix4fv(glGetUniformLocation(m_uGLID, _sName.c_str()), 1, GL_FALSE, glm::value_ptr(_mMatrix));
}

/// -----------------------------------------------