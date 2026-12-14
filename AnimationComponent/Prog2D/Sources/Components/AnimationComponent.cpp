#include "AnimationComponent.h"
#include "Components/SpriteRenderComponent.h"
#include "Core/Entity.h"

DERIVED_CLASS_IMPLEMENT(CAnimationComponent, EMPTY_MACRO)

CAnimationComponent::CAnimationComponent() : Super()
{

}

/// ----------------------------------------

void CAnimationComponent::Configure()
{
	Super::Configure();

	m_tActions.emplace_back(new CAction());

	for (CAction* pAction : m_tActions)
	{
		pAction->Initialize();
	}

	m_pDefaultAction = GetAction("walk");
}

/// ----------------------------------------

void CAnimationComponent::BeginPlay()
{
	Super::BeginPlay();

	m_eDirection = animation::EDirection::Right;
	m_tTags.emplace_back(animation::ETag::Run);
	StartAction("walk");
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

}

/// ----------------------------------------

void CAnimationComponent::StartAction(const CAction* _pAction, bool bForce /*= false*/)
{

}

/// ----------------------------------------

void CAnimationComponent::StopAction()
{

}

/// ----------------------------------------

const CAction* CAnimationComponent::GetAction(std::string _sActionName) const
{
	return nullptr;
}

/// ----------------------------------------