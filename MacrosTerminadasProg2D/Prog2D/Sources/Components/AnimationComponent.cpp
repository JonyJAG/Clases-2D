#include "AnimationComponent.h"
#include "Components/SpriteRenderComponent.h"
#include "Core/Entity.h"

DERIVED_CLASS_IMPLEMENT(CAnimationComponent, ANIMATION_VARIABLES, ANIMATION_VECTORS)

CAnimationComponent::CAnimationComponent() : Super()
{

}

/// ----------------------------------------

void CAnimationComponent::Configure(pugi::xml_node& _oRootNode)
{
	Super::Configure(_oRootNode);

	for (CActionList* pActionList : m_tActionLists)
	{
		pActionList->Configure();
	}

	m_pDefaultAction = GetAction(m_sDefaultActionID);

	StartAction(m_pDefaultAction);
}

/// ----------------------------------------

void CAnimationComponent::BeginPlay()
{
	Super::BeginPlay();
}

/// ----------------------------------------

void CAnimationComponent::PrePhysicsUpdate(float _fTimeStep)
{
	Super::PrePhysicsUpdate(_fTimeStep);

	if (m_pCurrentAction)
	{
		bool bHasFinished = m_pCurrentAction->Update(_fTimeStep);
		if (bHasFinished)
		{
			switch (m_pCurrentAction->GetOnEnd())
			{
				case animation::EOnEnd::SetAction:
				{
					StartAction(m_pCurrentAction->GetNextAction());
				}break;
// 				case animation::EOnEnd::HoldPose:
// 				case animation::EOnEnd::Loop:
				case animation::EOnEnd::Default:
				default:
				{
					StartAction(m_pDefaultAction, true);
				}break;
			}
		}


		if (CSpriteRenderComponent* pSpriteRenderComp = m_pEntity->GetComponent<CSpriteRenderComponent>())
		{
			pSpriteRenderComp->SetDirty();
			pSpriteRenderComp->SetTexture(m_pCurrentAction->GetTexture());
			pSpriteRenderComp->SetUVs(m_pCurrentAction->GetUVs());
		}
	}
}

/// ----------------------------------------

void CAnimationComponent::PostPhysicsUpdate(float _fTimeStep)
{
	Super::PostPhysicsUpdate(_fTimeStep);
}

/// ----------------------------------------

void CAnimationComponent::EndPlay()
{
	Super::EndPlay();
}

/// ----------------------------------------

void CAnimationComponent::Delete()
{
	Super::Delete();
}

/// ----------------------------------------

void CAnimationComponent::StartAction(std::string _sActionName, bool bForce /*= false*/)
{
	CAction* pAction = GetAction(_sActionName);
	if (pAction)
	{
		m_pCurrentAction = pAction;
		m_pCurrentAction->Start();
	}
}

/// ----------------------------------------

void CAnimationComponent::StartAction(CAction* _pAction, bool bForce /*= false*/)
{
	if (_pAction)
	{
		m_pCurrentAction = _pAction;
		m_pCurrentAction->Start();
	}
}

/// ----------------------------------------

void CAnimationComponent::StopAction()
{

}

/// ----------------------------------------

CAction* CAnimationComponent::GetAction(std::string _sActionName) const
{
	return m_tActionLists[0u]->m_tActions[0u];
}

/// ----------------------------------------