#pragma once

class CTexture
{
public:
  CTexture(const char* _sTexturePath, bool _bHasAlpha);
  //CTexture(float* _tData, bool _bHasAlpha);
  void SetGLID(unsigned int _uGLID) { m_uGLID = _uGLID; }
  unsigned int GetGLID() const { return m_uGLID; }
  const char* GetFilePath() const { return m_sFilePath; };
  bool IsValid() const { return m_bIsValid; };
private:
  // the program ID
  unsigned int m_uGLID;
  const char* m_sFilePath;

  bool m_bIsValid = false;
};