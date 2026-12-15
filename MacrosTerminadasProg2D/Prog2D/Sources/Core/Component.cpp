#include "Component.h"

BASE_CLASS_IMPLEMENT(CComponent, EMPTY_MACRO, EMPTY_MACRO)

/// ----------------------------------------

CComponent::CComponent()
{

}

/// ----------------------------------------

CComponent::~CComponent()
{

}

/// ----------------------------------------

void CComponent::Configure(pugi::xml_node& _oRootNode)
{
	if (_oRootNode)
	{
		Deserialize(_oRootNode);
	}
}

/// ----------------------------------------

void CComponent::BeginPlay()
{
}

/// ----------------------------------------

void CComponent::PrePhysicsUpdate(float _fTimeStep)
{
}

/// ----------------------------------------

void CComponent::PostPhysicsUpdate(float _fTimeStep)
{
}

/// ----------------------------------------

void CComponent::EndPlay()
{
}

/// ----------------------------------------

void CComponent::Delete()
{
}

/// ----------------------------------------
