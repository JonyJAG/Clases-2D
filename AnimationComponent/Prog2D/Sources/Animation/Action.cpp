#include "Action.h"
#include "Render/RenderEngine.h"

CAction::CAction()
{

}

///  ---------------------------------

void CAction::Initialize()
{
	m_pTexture = CRenderEngine::GetInstance()->LoadTexture(m_sTextureFilePath);

	static unsigned int uTextureNumFramesWidth = 9u;
	static unsigned int uTextureNumFramesHeight = 9u;

	static unsigned int uNumFrames = 4u;

	static unsigned int uStartFrameX = 5u;
	static unsigned int uStartFrameY = 5u;

	m_tFrames.resize(uNumFrames);

	unsigned int uCurrentFrameX = uStartFrameX;
	unsigned int uCurrentFrameY = uStartFrameY;

	float fSizeFrameU = 1.f / static_cast<float>(uTextureNumFramesWidth);
	float fSizeFrameV = 1.f / static_cast<float>(uTextureNumFramesHeight);

	for (unsigned int i = 0; i < uNumFrames; ++i)
	{
		m_tFrames[i].vUVs.x = static_cast<float>(uCurrentFrameX) * fSizeFrameU;
		m_tFrames[i].vUVs.y = static_cast<float>(uCurrentFrameY) * fSizeFrameV;

		m_tFrames[i].vUVs.z = static_cast<float>(++uCurrentFrameX) * fSizeFrameU;
		m_tFrames[i].vUVs.w = static_cast<float>(++uCurrentFrameY) * fSizeFrameV;

		if (uCurrentFrameX >= uTextureNumFramesWidth)
		{
			uCurrentFrameX -= uTextureNumFramesWidth;
		}
		if (uCurrentFrameY >= uTextureNumFramesHeight)
		{
			uCurrentFrameY -= uTextureNumFramesHeight;
		}
	}

	static float fFPS = 24.f;

	m_fFPS = fFPS;
	m_fFPSMult = 1.f / m_fFPS;

	static std::string sRun("walk");
	m_sName = sRun;

	m_eOnEnd = animation::EOnEnd::Loop;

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
