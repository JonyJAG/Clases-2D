#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Core/Singleton.h"

#include <vector>
#include <map>
#include <string>

typedef unsigned int TVAO;
typedef unsigned int TVBO;
typedef unsigned int TEBO;

class CTexture;
class CShader;

struct SVertex
{
	SVertex() : vPos(glm::vec3(0.f, 0.f, 0.f)), vUVs(glm::vec2(0.f, 0.f)) {};
	SVertex(glm::vec3 _vPos, glm::vec2 _vUVs) : vPos(_vPos), vUVs(_vUVs) {};
	SVertex(const SVertex& _other) : vPos(_other.vPos), vUVs(_other.vUVs) {};
	SVertex(SVertex&& _other) : vPos(_other.vPos), vUVs(_other.vUVs) {};
	SVertex& operator=(const SVertex& _lhs)
	{
		vPos = _lhs.vPos;
		vUVs = _lhs.vUVs;

		return *this;
	};
	~SVertex() {};

	glm::vec3 vPos;
	glm::vec2 vUVs;
};

struct SQuad
{
	TVAO* pVAO = nullptr;
	TVBO* pVBO = nullptr;
	TEBO* pEBO = nullptr;

	glm::vec2 vPos;
	glm::vec2 vPivot;
	glm::vec2 vSize;
	float fRotZ = 0.f;

	CTexture* pTexture = nullptr;
	CShader* pShader = nullptr;

	glm::vec4 cColor = glm::vec4(1.f, 1.f, 1.f, 1.f);

	int iDrawPriority = 0;

	void ConfigureQuad(const glm::vec2& _vPos, const glm::vec2& _vPivot, const glm::vec2& _vSize, const glm::vec4& _vUVs, float _fRotZ, const glm::vec4& _cColor = glm::vec4(1.f, 1.f, 1.f, 1.f), CTexture* _pTexture = nullptr, CShader* _pShader = nullptr); // SOLO LO VA A PODER LLAMAR EL RENDER ENGINE
	void DrawQuad(); // SOLO LO VA A PODER LLAMAR EL RENDER ENGINE
	void CleanQuad();
};

class CRenderEngine : public ISingleton<CRenderEngine>
{
public:
	bool InitWindow(const glm::vec2& _vWindowSize);
	void DeleteWindow();

	void SetWindowSize(const glm::vec2& _vWindowSize);;
	const glm::vec2& GetWindowSize() const { return m_vWindowSize; };

	GLFWwindow* GetWindow() const { return m_pWindow; };

	void RenderFrame();

	TVAO* GetAvailableVAO();
	void ReleaseVAO(TVAO*& _pVAO_);
	TVBO* GetAvailableVBO();
	void ReleaseVBO(TVBO*& _pVBO_);
	TEBO* GetAvailableEBO();
	void ReleaseEBO(TEBO*& _pEBO_);
	SQuad* GetAvailableQuad();
	void ReleaseQuad(SQuad*& _pQuad_);

	void DrawQuad(const glm::vec2& _vPos, const glm::vec2& _vPivot, const glm::vec2& _vSize, const glm::vec4& _vUVs, float _fRotZ, const glm::vec4& _cColor = glm::vec4(1.f, 1.f, 1.f, 1.f), CTexture* _pTexture = nullptr, CShader* _pShader = nullptr);

	void AddPersistentQuad(SQuad* _pQuad);
	void RemovePersistentQuad(SQuad* _pQuad);

	const glm::mat4& GetViewMatrix() const { return m_mView; };
	const glm::mat4& GetProjectionMatrix() const { return m_mProjection; };

	CShader* GetShader(const std::string& _sShaderName);
	CShader* GetDefaultShader();
	const std::string& GetDefaultShaderID() const;

	CTexture* LoadTexture(const std::string& _sTextureFilePath);
	void UnloadTexture(CTexture* _pTexture);
	CTexture* GetDefaultTexture() const { return m_pDefaultTexture; };
	const std::string& GetDefaultTextureFilePath() const;

	void SetDrawPriorityDirty() { m_bDrawPriorityIsDirty = true; };
private:
	
	struct SSharedTexture
	{
		SSharedTexture() : pTexture(nullptr), uNumReferences(0u) {};
		SSharedTexture(CTexture* _pTexture, unsigned int _uNumReferences) : pTexture(_pTexture), uNumReferences(_uNumReferences) {};
		SSharedTexture(const SSharedTexture& _other) : pTexture(_other.pTexture), uNumReferences(_other.uNumReferences) {};
		SSharedTexture(SSharedTexture&& _other) : pTexture(_other.pTexture), uNumReferences(_other.uNumReferences) {};
		SSharedTexture& operator=(SSharedTexture&& _rhs)
		{
			pTexture = _rhs.pTexture;
			uNumReferences = _rhs.uNumReferences;
			return *this;
		};
		~SSharedTexture() { uNumReferences = 0u; pTexture = nullptr; }

		void IncNumReferences();
		void Delete();;

		CTexture* pTexture = nullptr;
		unsigned int uNumReferences = 0u;
	};

	void LoadAllShaders();
	void UnloadAllShaders();

private:
	const unsigned int uMAX_QUAD_SIZE = 1024u * 512u;
	GLFWwindow* m_pWindow = nullptr;
	glm::vec2 m_vWindowSize;

	//VAO
	TVAO* m_tBufferVAO = nullptr;
	std::vector<TVAO*> m_tVAOs;
	//VBO
	TVBO* m_tBufferVBO = nullptr;
	std::vector<TVBO*> m_tVBOs;
	//EBO
	TEBO* m_tBufferEBO = nullptr;
	std::vector<TEBO*> m_tEBOs;
	//Quad
	SQuad* m_tBufferQuad = nullptr;
	std::vector<SQuad*> m_tQuads;

	std::vector<SQuad*> m_tQuadsToDraw;
	std::vector<SQuad*> m_tPersistentQuadsToDraw;

	glm::vec3 m_vCameraPos = glm::vec3(0.f, 0.f, 3.f);

	glm::mat4 m_mView;
	glm::mat4 m_mProjection;


	std::map<std::string, CShader*> m_tShaders;
	CShader* m_pDefaultShader;

	std::map<std::string, SSharedTexture> m_tTextures;
	CTexture* m_pDefaultTexture;


	float m_fNear = 0.1f;
	float m_fFar = 100.f;

	bool m_bDrawPriorityIsDirty = true;
};