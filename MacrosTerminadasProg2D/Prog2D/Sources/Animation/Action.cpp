#include "Action.h"
#include "Render/RenderEngine.h"

BASE_CLASS_IMPLEMENT(animation::SFrame, FRAME_VARIABLES, FRAME_VECTORS)

BASE_CLASS_IMPLEMENT(CAction, ACTION_VARIABLES, ACTION_VECTORS)

///  ---------------------------------

CAction::CAction()
{

}

void CAction::Configure()
{
	if (!m_sFilePath.empty())
	{
		pugi::xml_document oDoc;
		pugi::xml_parse_result oResult = oDoc.load_file(m_sFilePath.c_str());
		if (oResult)
		{
			pugi::xml_node oRootNode = oDoc.root();
			Deserialize(oRootNode);
		}
	}
	Initialize();
}

///  ---------------------------------

void CAction::Initialize()
{
	m_pTexture = CRenderEngine::GetInstance()->LoadTexture(m_sTextureFilePath);
	m_fFPSMult = 1.f / m_fFPS;
	m_fDuration = static_cast<float>(m_tFrames.size()) * m_fFPSMult;
}

///  ---------------------------------

void CAction::Start()
{
	SetFrame(0.f);
}

///  ---------------------------------

bool CAction::Update(float _fTimeStep)
{
	bool bHasFinished = false;

	m_fCurrentTime += _fTimeStep;
	//Duration 10.f// fCurrentTime = 10.1f
	if (m_eOnEnd == animation::EOnEnd::Loop)
	{
		while (m_fCurrentTime >= m_fDuration)
		{
			m_fCurrentTime -= m_fDuration;
		}
	}

	SetTime(m_fCurrentTime);

	if (m_eOnEnd != animation::EOnEnd::Loop && m_eOnEnd != animation::EOnEnd::HoldPose && m_fCurrentTime >= m_fDuration)
	{
		bHasFinished = true;
	}

	return bHasFinished;
}

///  ---------------------------------

void CAction::Delete()
{
	 CRenderEngine::GetInstance()->UnloadTexture(m_pTexture);
}

///  ---------------------------------

void CAction::SetTime(float _fTime)
{
	m_fCurrentTime = _fTime;
	
	if (m_fCurrentTime > m_fDuration)
	{
		m_fCurrentTime = m_fDuration;
	}

	m_fCurrentFrame = GetFrameFromTime(m_fCurrentTime);
}

///  ---------------------------------

float CAction::GetTimeFromFrame(float _fFrame)
{
	float fRet = _fFrame * m_fFPSMult;

	if (fRet > m_fDuration)
	{
		fRet = m_fDuration;
	}

	return fRet;
}

///  ---------------------------------

void CAction::SetFrame(float _fFrame)
{
	m_fCurrentFrame = _fFrame;

	if (m_fCurrentFrame > static_cast<float>(m_tFrames.size() - 1u))
	{
		m_fCurrentFrame = static_cast<float>(m_tFrames.size() - 1u);
	}
	m_fCurrentTime = GetTimeFromFrame(m_fCurrentFrame);
}


///  ---------------------------------

float CAction::GetFrameFromTime(float _fTime)
{
	float fRet = _fTime / m_fFPSMult;

	if (fRet > static_cast<float>(m_tFrames.size() - 1u))
	{
		fRet = static_cast<float>(m_tFrames.size() - 1u);
	}
	return fRet;
}

///  ---------------------------------

glm::vec4 CAction::GetUVs() const
{
	return m_tFrames[0u]->m_vUVs;
}

///  ---------------------------------
