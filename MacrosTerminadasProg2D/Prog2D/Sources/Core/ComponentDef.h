#pragma once

#include <string>

#include "GlobalDefines.h"

class CEntity;

class CComponentDef
{
  BASE_CLASS(CComponentDef)
public:
  CComponentDef();
  virtual ~CComponentDef();

  virtual void Configure(pugi::xml_node& _oRootNode, CEntity& _rOwnerEntity); //El que se va a llamar para deserializar el XML
protected:
private:

#define COMPONENT_DEF_VARIABLES(CALL_) \
CALL_(std::string, sID) \
CALL_(unsigned int, uPriority) 

  COMPONENT_DEF_VARIABLES(DECLARE_VAR)
};