#include "Entity.h"
#include "Core/ComponentDef.h"

BASE_CLASS_IMPLEMENT(CEntity, ENTITY_VARIABLES, ENTITY_VECTORS)


/// ----------------------------------------

CEntity::CEntity() : m_vPos(glm::vec2(0.f, 0.f)), m_fRot(0.f)
{

}

/// ----------------------------------------

CEntity::~CEntity()
{

}

/// ----------------------------------------

void CEntity::Configure(const std::string& _sFilePath)
{
	pugi::xml_document oDoc;
	pugi::xml_parse_result oResult = oDoc.load_file(_sFilePath.c_str());
	if (oResult)
	{
		pugi::xml_node oRootNode = oDoc.root();
		Deserialize(oRootNode);
		
		for (CComponentDef* pComp : m_tComponentDefs)
		{
			pComp->Configure(oRootNode, *this);
		}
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
