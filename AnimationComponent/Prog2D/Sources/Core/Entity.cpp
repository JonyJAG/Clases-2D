#include "Entity.h"

/// ----------------------------------------

CEntity::CEntity() : m_vPos(glm::vec2(0.f, 0.f)), m_fRot(0.f)
{

}

/// ----------------------------------------

CEntity::~CEntity()
{

}

/// ----------------------------------------

void CEntity::Configure()
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->Configure();
	}
}

/// ----------------------------------------

void CEntity::BeginPlay()
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->BeginPlay();
	}
}

/// ----------------------------------------

void CEntity::PrePhysicsUpdate(float _fTimeStep)
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->PrePhysicsUpdate(_fTimeStep);
	}
}

/// ----------------------------------------

void CEntity::PostPhysicsUpdate(float _fTimeStep)
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->PostPhysicsUpdate(_fTimeStep);
	}
}

/// ----------------------------------------

void CEntity::EndPlay()
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->EndPlay();
	}
}

/// ----------------------------------------

void CEntity::Delete()
{
	for (CComponent* pComp : m_tComponents)
	{
		pComp->Delete();
	}
}

/// ----------------------------------------
