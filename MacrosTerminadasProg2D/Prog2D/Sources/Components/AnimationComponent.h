#pragma once

#include "Core/Component.h"
#include "Animation/ActionList.h"

class CAnimationComponent : public CComponent
{
  DERIVED_CLASS(CAnimationComponent, CComponent)
public:
  CAnimationComponent();
  virtual ~CAnimationComponent() {};

  /*CComponent*/
  virtual void Configure(pugi::xml_node& _oRootNode) override; //El que se va a llamar para deserializar el XML
  virtual void BeginPlay() override; //Se llama al ser añadido a la escen. Va llamar a todos los BeginPlay de los componentes despues de que se haya deserializado
  virtual void PrePhysicsUpdate(float _fTimeStep) override;
  virtual void PostPhysicsUpdate(float _fTimeStep) override;
  virtual void EndPlay() override; //Se llama al ser borrado de la escena.
  virtual void Delete() override; // Para borrar todo lo que sobreviva a ser eliminado de la escena pero no descargado

  /*CAnimationComponent*/
  void StartAction(std::string _sActionName, bool bForce = false);
  void StartAction(CAction* _pAction, bool bForce = false);
  void StopAction();

  CAction* GetAction(std::string _sActionName) const;
  CAction* GetCurrentAction() const { return m_pCurrentAction; };

private:
#define ANIMATION_VARIABLES(CALL_) \
CALL_(std::string, sDefaultActionID)

#define ANIMATION_VECTORS(CALL_) \
CALL_(CActionList, tActionLists)

	ANIMATION_VARIABLES(DECLARE_VAR)
	ANIMATION_VECTORS(DECLARE_VECTOR)

  CAction* m_pCurrentAction = nullptr;
  CAction* m_pDefaultAction = nullptr;

  animation::EDirection m_eDirection;
  animation::TTags m_tTags;
};