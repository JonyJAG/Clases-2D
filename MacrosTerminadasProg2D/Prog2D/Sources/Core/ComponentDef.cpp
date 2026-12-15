#include "ComponentDef.h"

#include "Core/Entity.h"
#include "Components/SpriteRenderComponent.h"
#include "Components/AnimationComponent.h"

BASE_CLASS_IMPLEMENT(CComponentDef, COMPONENT_DEF_VARIABLES, EMPTY_MACRO)

/// ----------------------------------------

CComponentDef::CComponentDef()
{

}

/// ----------------------------------------

CComponentDef::~CComponentDef()
{

}

/// ----------------------------------------

void CComponentDef::Configure(pugi::xml_node& _oRootNode, CEntity& _rOwnerEntity)
{
	CComponent* pNewComp = nullptr;

	std::string sXPath = "descendant-or-self::CComponentDef[@sID='";
	if (m_sID == "CSpriteRenderComponent")
	{
		pNewComp = _rOwnerEntity.AddComponent<CSpriteRenderComponent>();
	}
	else if (m_sID == "CAnimationComponent")
	{
		pNewComp = _rOwnerEntity.AddComponent<CAnimationComponent>();
	}

	if (pNewComp)
	{
		sXPath.append(m_sID);
		sXPath.append("']");
		pugi::xpath_node oNode = _oRootNode.select_node(sXPath.c_str());
		if (oNode.node())
		{
			pugi::xml_node oXMLNode = oNode.node();
			pNewComp->Configure(oXMLNode);
		}
	}
}