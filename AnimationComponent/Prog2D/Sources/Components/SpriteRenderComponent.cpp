#include "SpriteRenderComponent.h"
#include "Render/RenderEngine.h"
#include "Core/Entity.h"

#include "External/pugixml.hpp"

#include "Components/AnimationComponent.h"

DERIVED_CLASS_IMPLEMENT(CSpriteRenderComponent, SPRITE_RENDER_VARIABLES)

CSpriteRenderComponent::CSpriteRenderComponent() : Super()
{

}

/// ----------------------------------------

void CSpriteRenderComponent::Configure()
{
	Super::Configure();

	pugi::xml_document oDoc;
	pugi::xml_parse_result oResult = oDoc.load_file("entities/ethan.ed");
	if (oResult)
	{
		pugi::xml_node oRootNode = oDoc.root();
		if (oRootNode)
		{
			pugi::xpath_node oCompNode = oRootNode.select_node("//CComponent[@sID='CSpriteRenderComponent']");
			if (oCompNode.node())
			{
				Deserialize(oCompNode);
				int a = 0;
				(void)a;
			}
		}
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::BeginPlay()
{
	Super::BeginPlay();

	m_pQuad = CRenderEngine::GetInstance()->GetAvailableQuad();
	if (m_pQuad)
	{
		CRenderEngine::GetInstance()->AddPersistentQuad(m_pQuad);
		m_bIsDirty = true;
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::PrePhysicsUpdate(float _fTimeStep)
{
	Super::PrePhysicsUpdate(_fTimeStep);
}

/// ----------------------------------------

void CSpriteRenderComponent::PostPhysicsUpdate(float _fTimeStep)
{
	Super::PostPhysicsUpdate(_fTimeStep);

	if (m_pQuad)
	{
		m_pQuad->vPos = m_pEntity->GetPos();
		m_pQuad->fRotZ = m_pEntity->GetRot();
		m_pQuad->vPivot = m_vPivot;
		m_pQuad->cColor = m_cColor;
		if (m_pQuad->iDrawPriority != m_iDrawPriority)
		{
			m_pQuad->iDrawPriority = m_iDrawPriority;
			CRenderEngine::GetInstance()->SetDrawPriorityDirty();
		}
	}

	// En este punto nuesto Quad tiene que ser valido y estar configurado 
	if (m_bIsDirty)
	{
		if (!m_pShader)
		{
			m_pShader = CRenderEngine::GetInstance()->GetDefaultShader();
			m_sShaderID = CRenderEngine::GetInstance()->GetDefaultShaderID();
		}
		if (!m_pTexture)
		{
			m_pTexture = CRenderEngine::GetInstance()->GetDefaultTexture();
			m_sTextureFilePath = CRenderEngine::GetInstance()->GetDefaultTextureFilePath();
		}

		m_pQuad->ConfigureQuad(m_pEntity->GetPos(), m_vPivot, m_vSize, m_vUVs, m_pEntity->GetRot(), m_cColor, m_pTexture, m_pShader);

		m_bIsDirty = false;
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::EndPlay()
{
	Super::EndPlay();
	if (m_pQuad)
	{
		CRenderEngine::GetInstance()->RemovePersistentQuad(m_pQuad);
		m_pQuad->CleanQuad();
		CRenderEngine::GetInstance()->ReleaseQuad(m_pQuad);
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::Delete()
{
	Super::Delete();
}

/// ----------------------------------------

void CSpriteRenderComponent::SetSize(const glm::vec2& _vSize)
{
	if (!IsDirty()  && m_vSize != _vSize)
	{
		SetDirty();
	}

	m_vSize = _vSize;
}

/// ----------------------------------------

void CSpriteRenderComponent::SetUVs(const glm::vec4& _vUVs)
{
	if (!IsDirty() && m_vUVs != _vUVs)
	{
		SetDirty();
	}

	m_vUVs = _vUVs;
}

/// ----------------------------------------


void CSpriteRenderComponent::SetShader(const std::string& _sShaderID)
{
	m_sShaderID = _sShaderID;
	m_pShader = CRenderEngine::GetInstance()->GetShader(m_sShaderID);
	if (!m_pShader)
	{
		m_pShader = CRenderEngine::GetInstance()->GetDefaultShader();
		m_sShaderID = CRenderEngine::GetInstance()->GetDefaultShaderID();
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::SetTexture(const std::string& _sTextureFilePath)
{
	m_sTextureFilePath = _sTextureFilePath;
	m_pTexture = CRenderEngine::GetInstance()->LoadTexture(m_sTextureFilePath);
	if (!m_pTexture)
	{
		m_pTexture = CRenderEngine::GetInstance()->GetDefaultTexture();
		m_sTextureFilePath = CRenderEngine::GetInstance()->GetDefaultTextureFilePath();
	}
}

/// ----------------------------------------

void CSpriteRenderComponent::SetDrawPriority(int _iDrawPriority)
{
	m_iDrawPriority = _iDrawPriority;
}

/// ----------------------------------------
