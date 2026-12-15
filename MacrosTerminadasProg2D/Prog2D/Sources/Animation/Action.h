#pragma once

#include <vector>
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Core/GlobalDefines.h"

class CTexture;

namespace animation
{
	DECLARE_ENUM(EDirection, None, Left, Down, Up, Right)
	DECLARE_ENUM(ETag, None, Run, Bike, Swim)
	DECLARE_ENUM(EOnEnd, Default, SetAction, HoldPose, Loop)

	typedef std::vector<animation::ETag> TTags;

	struct SFrame
	{
		BASE_CLASS(SFrame)
	public:
		SFrame() : m_vUVs(glm::vec4(0.f, 0.f, 1.f, 1.f)) {};
		SFrame(const glm::vec4& _vUVs) : m_vUVs(_vUVs) {};
		SFrame(const SFrame& _other) : m_vUVs(_other.m_vUVs) {};
		SFrame(SFrame&& _other) noexcept : m_vUVs(_other.m_vUVs) {};
		SFrame& operator=(SFrame&& _rhs) noexcept
		{
			m_vUVs = _rhs.m_vUVs;
			return *this;
		};
		~SFrame() {};
		
#define FRAME_VARIABLES(CALL_) \
CALL_(glm::vec4, vUVs) \

#define FRAME_VECTORS(CALL_) \

	public:
		FRAME_VARIABLES(DECLARE_VAR)
		FRAME_VECTORS(DECLARE_VECTOR)
	};

	typedef std::vector<SFrame> TFrames;
}

class CAction 
{
	BASE_CLASS(CAction)
public:
  CAction();
  virtual ~CAction() {};

  /*CAction*/
	void Configure();
	void Initialize();
	void Start();
	bool Update(float _fTimeStep);
	void Delete();

	void SetTime(float _fTime);
	void SetFrame(float _fFrame);

	float GetTimeFromFrame(float _fFrame);
	float GetFrameFromTime(float _fTime);

	animation::EOnEnd GetOnEnd() const { return m_eOnEnd; }
	std::string GetNextAction() const { return m_sNextAction; }

	std::string GetTexture() const { return m_sTextureFilePath; }

	glm::vec4 GetUVs() const;

private:
#define ACTION_VARIABLES(CALL_) \
CALL_(std::string, sName) \
CALL_(animation::EDirection, eDirection) \
CALL_(animation::ETag, eTag) \
CALL_(animation::EOnEnd, eOnEnd) \
CALL_(std::string, sNextAction) \
CALL_(float, fFPS) \
CALL_(std::string, sTextureFilePath) \
CALL_(std::string, sFilePath)

#define ACTION_VECTORS(CALL_) \
CALL_(animation::SFrame, tFrames)

	ACTION_VARIABLES(DECLARE_VAR)
	ACTION_VECTORS(DECLARE_VECTOR)

	CTexture* m_pTexture;
	
	float m_fFPSMult;

	float m_fCurrentTime = 0.f;
	float m_fCurrentFrame = 0.f;
	float m_fDuration = 0.f;
};

typedef std::vector<CAction*> TActions;