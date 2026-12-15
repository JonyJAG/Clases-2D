#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <string>
#include <vector>
#include <algorithm>

#include "Component.h"
#include "Components/SpriteRenderComponent.h"

class CComponentDef;

class CEntity
{
  BASE_CLASS(CEntity)
public:
  CEntity();
  ~CEntity();

  void Configure(const std::string& _sFilePath); //El que se va a llamar para deserializar el XML

  void BeginPlay(); //Se llama al ser añadido a la escen. Va llamar a todos los BeginPlay de los componentes despues de que se haya deserializado

  void PrePhysicsUpdate(float _fTimeStep);
  void PostPhysicsUpdate(float _fTimeStep);

  void EndPlay(); //Se llama al ser borrado de la escena.

  void Delete(); // Para borrar todo lo que sobreviva a ser eliminado de la escena pero no descargado

  template <class T>
  T* AddComponent()
  {
		if (T* pComp = GetComponent<T>())
		{
			return pComp;
		}

    T* pNewComp = new T();
    if (!pNewComp)
    {
      return nullptr;
    }

    CComponent* pComp = dynamic_cast<CComponent*>(pNewComp);
    if(!pComp)
    {
      assert(false);
      delete pNewComp;
      return nullptr;
    }
    else
    {
      pComp->SetEntity(this);
      m_tComponents.emplace_back(pComp);
      sort(m_tComponents.begin(), m_tComponents.end(), [](const CComponent* _lhs, const CComponent* _rhs) { return _lhs->GetPriority() > _rhs->GetPriority(); });
      return pNewComp;
    }
  }

  template <class T>
  T* GetComponent()
  {
    T* pReturn = nullptr;

    size_t uNumComp = m_tComponents.size();
    for (unsigned int i = 0u; i < uNumComp; ++i)
    {
      pReturn = dynamic_cast<T*>(m_tComponents[i]);
      if (pReturn)
      {
        break;
      }
    }

    return pReturn;
  }

  const glm::vec2& GetPos() const { return m_vPos; };
	void SetPos(const glm::vec2& _vNewPos) { m_vPos = _vNewPos; };

	float GetRot() const { return m_fRot; };
	void SetRot(float _fRot) { m_fRot = _fRot; };


private:
    
#define ENTITY_VARIABLES(CALL_) 

#define ENTITY_VECTORS(CALL_) \
CALL_(CComponentDef, tComponentDefs)

  ENTITY_VARIABLES(DECLARE_VAR)

  ENTITY_VECTORS(DECLARE_VECTOR)

  std::vector<CComponent*> m_tComponents;

  glm::vec2 m_vPos;
  float m_fRot;
};