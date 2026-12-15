#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <string>
#include <vector>

#include "GlobalDefines.h"

class CEntity;

class CComponent
{
  BASE_CLASS(CComponent)
public:
  CComponent();
  virtual ~CComponent();

  virtual void Configure(pugi::xml_node& _oRootNode); //El que se va a llamar para deserializar el XML

  virtual void BeginPlay(); //Se llama al ser añadido a la escen. Va llamar a todos los BeginPlay de los componentes despues de que se haya deserializado

  virtual void PrePhysicsUpdate(float _fTimeStep);
  virtual void PostPhysicsUpdate(float _fTimeStep);

  virtual void EndPlay(); //Se llama al ser borrado de la escena.

  virtual void Delete(); // Para borrar todo lo que sobreviva a ser eliminado de la escena pero no descargado

  unsigned int GetPriority() const { return m_uPriority; };

  CEntity* GetEntity() const { return m_pEntity; };
  void SetEntity(CEntity* _pEntity) { m_pEntity = _pEntity; };
protected:
  CEntity* m_pEntity = nullptr;
private:
  unsigned int m_uPriority = 0u;
};