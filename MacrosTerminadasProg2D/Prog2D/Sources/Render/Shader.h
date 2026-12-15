#pragma once

#include <glad/glad.h> // include glad to get all the required OpenGL headers
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>


class CShader
{
public:
  
  // constructor reads and builds the shader
  CShader(const char* vertexPath, const char* fragmentPath);
  ~CShader();
  // use/activate the shader
  void Use();
  // utility uniform functions
  void SetBool(const std::string& _sName, bool _bValue) const;
  void SetInt(const std::string& _sName, int _iValue) const;
  void SetFloat(const std::string& _sName, float _fValue) const;
  void SetVec2(const std::string& _sName, float _x, float _y) const;
  void SetVec3(const std::string& _sName, float _x, float _y, float _z) const;
  void SetVec4(const std::string& _sName, float _x, float _y, float _z, float _w) const;
  void SetMatrix(const std::string& _sName, const glm::mat4& _mMatrix) const;
  unsigned int GetGLID() const { return m_uGLID; }

private:
  // the program ID
  unsigned int m_uGLID;
};