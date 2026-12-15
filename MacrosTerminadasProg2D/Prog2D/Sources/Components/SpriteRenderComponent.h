#pragma once

#include "Core/Component.h"

class CTexture;
class CShader;
struct SQuad;

class CSpriteRenderComponent : public CComponent
{
  DERIVED_CLASS(CSpriteRenderComponent, CComponent)
public:
  CSpriteRenderComponent();
  virtual ~CSpriteRenderComponent() {};

  /*CComponent*/
  virtual void Configure(pugi::xml_node& _oRootNode); //El que se va a llamar para deserializar el XML
  virtual void BeginPlay(); //Se llama al ser añadido a la escen. Va llamar a todos los BeginPlay de los componentes despues de que se haya deserializado
  virtual void PrePhysicsUpdate(float _fTimeStep);
  virtual void PostPhysicsUpdate(float _fTimeStep);
  virtual void EndPlay(); //Se llama al ser borrado de la escena.
  virtual void Delete(); // Para borrar todo lo que sobreviva a ser eliminado de la escena pero no descargado

  /*CSpriteRenderComponent*/
  void SetSize(const glm::vec2& _vSize);
  const glm::vec2& GetSize() const { return m_vSize; };
	void SetPivot(const glm::vec2& _vPivot) { m_vPivot = _vPivot; };
	const glm::vec2& GetPivot() const { return m_vPivot; };
	void SetUVs(const glm::vec4& _vUVs);
	const glm::vec4& GetUVs() const { return m_vUVs; };
  void SetColor(const glm::vec4& _cColor) { m_cColor = _cColor; };
	const glm::vec4& GetColor() const { return m_cColor; };

  void SetShader(const std::string& _sShaderID);
  CShader* GetShader() const { return m_pShader; };
	void SetTexture(const std::string& _sTextureFilePath);
	CTexture* GetTexture() const { return m_pTexture; };

  void SetDirty() { m_bIsDirty = true; }
  bool IsDirty() const { return m_bIsDirty; }

  int GetDrawPriority() const { return m_iDrawPriority; };
  void SetDrawPriority(int _iDrawPriority);
private:

#define SPRITE_RENDER_VARIABLES(CALL_) \
CALL_(glm::vec2, vSize) \
CALL_(glm::vec2, vPivot) \
CALL_(glm::vec4, vUVs) \
CALL_(glm::vec4, cColor) \
CALL_(std::string, sShaderID) \
CALL_(std::string, sTextureFilePath) \
CALL_(int, iDrawPriority) \

  SPRITE_RENDER_VARIABLES(DECLARE_VAR)

  CShader* m_pShader = nullptr;
	CTexture* m_pTexture = nullptr;
  SQuad* m_pQuad = nullptr;

  bool m_bIsDirty = false;
};