#include "Texture.h"
#include "External/stb_image_implementation.h"
#include <iostream>
#include <glad/glad.h> // include glad to get all the required OpenGL headers
//#include <string>

/// -----------------------------------------------

CTexture::CTexture(const char* _sTexturePath, bool _bHasAlpha)
  : m_sFilePath(_sTexturePath), m_bIsValid(false)
{  
  glGenTextures(1, &m_uGLID);

  glBindTexture(GL_TEXTURE_2D, m_uGLID);


  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int width, height, nrChannels;
  stbi_set_flip_vertically_on_load(true);
  unsigned char* data = stbi_load(m_sFilePath, &width, &height, &nrChannels, 0);
  if(data)
  {
    m_bIsValid = true;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    if(_bHasAlpha)
    {
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    else
    {
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    }
    glGenerateMipmap(GL_TEXTURE_2D);
    
  }
  else
  {
    std::cout << "Failed to load texture " << _sTexturePath << std::endl;
    m_bIsValid = false;
  }

  stbi_image_free(data);
}