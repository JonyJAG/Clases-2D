#pragma once

#include <vector>
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

class CTexture;

namespace animation
{
	enum class EDirection
	{
		None = 0,
		Left,
		Down,
		Up,
		Right
	};

	enum class ETag
	{
		None = 0,
		Run,
		Bike,
		Swim
	};

	enum class EOnEnd
	{
		Default = 0,
		SetAction,
		HoldPose,
		Loop
	};

	typedef std::vector<animation::ETag> TTags;

	struct SFrame
	{
		SFrame() : vUVs(glm::vec4(0.f, 0.f, 1.f, 1.f)) {};
		SFrame(const glm::vec4& _vUVs) : vUVs(_vUVs) {};
		SFrame(const SFrame& _other) : vUVs(_other.vUVs) {};
		SFrame(SFrame&& _other) noexcept : vUVs(_other.vUVs) {};
		SFrame& operator=(SFrame&& _rhs) noexcept
		{
			vUVs = _rhs.vUVs;
			return *this;
		};
		~SFrame() {};

		glm::vec4 vUVs = glm::vec4(0.f, 0.f, 1.f, 1.f);
	};

	typedef std::vector<SFrame> TFrames;
}

class CAction 
{
public:
  CAction();
  virtual ~CAction() {};

  /*CAction*/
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

private:
	std::string m_sName;
	animation::TFrames m_tFrames;
	std::string m_sTextureFilePath;
	CTexture* m_pTexture;
	
  animation::EDirection m_eDirection;
  animation::TTags m_tTag;

	animation::EOnEnd m_eOnEnd = animation::EOnEnd::Default;
	std::string m_sNextAction;

	float m_fFPS;
	float m_fFPSMult;

	float m_fCurrentTime = 0.f;
	float m_fCurrentFrame = 0.f;
	float m_fDuration = 0.f;
};

typedef std::vector<CAction*> TActions;