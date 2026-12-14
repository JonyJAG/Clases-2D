#include "RenderEngine.h"

#include <iostream>
#include <fstream>
#include <string>

#include "Render/Shader.h"
#include "Render/Texture.h"

#include <algorithm>

/// ----------------------------------------

namespace RenderEngineUtils
{
	const unsigned int tQuadIndices[6u] =
	{
		0, 1, 2,
		1, 3, 2
	};
	const unsigned long long uSIZE_OF_QUAD_INDICES = sizeof(unsigned int) * 6;
	const unsigned long long uSIZE_OF_QUAD_VERTICES = sizeof(SVertex) * 4;
	const unsigned long long uSIZE_STRIDE_QUAD_VERTICES = 5 * sizeof(float);
	const unsigned long long uSIZE_START_QUAD_UVS = 3 * sizeof(float);

	const std::string sDEFAULT_SHADER_ID = "BaseTextureShader";
	const std::string sDEFAULT_TEXTURE_FILE_PATH = "textures/checker.jpg";
}

/// ----------------------------------------

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);

	CRenderEngine::GetInstance()->SetWindowSize(glm::vec2(static_cast<float>(width), static_cast<float>(height)));
}

/// ----------------------------------------

bool CRenderEngine::InitWindow(const glm::vec2& _vWindowSize)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	m_pWindow = glfwCreateWindow(static_cast<int>(_vWindowSize.x), static_cast<int>(_vWindowSize.y), "Clase 2026", NULL, NULL);
	if (m_pWindow == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return false;
	}

	m_fNear = 0.1f;
	m_fFar = 100.f;
	SetWindowSize(_vWindowSize);

	glfwMakeContextCurrent(m_pWindow);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	glViewport(0, 0, static_cast<int>(m_vWindowSize.x), static_cast<int>(m_vWindowSize.y));
	glfwSetFramebufferSizeCallback(m_pWindow, framebuffer_size_callback);

	//VAO
	m_tBufferVAO = new TVAO[uMAX_QUAD_SIZE];
	glGenVertexArrays(uMAX_QUAD_SIZE, m_tBufferVAO);
	m_tVAOs.reserve(uMAX_QUAD_SIZE);
	//VBO
	m_tBufferVBO = new TVBO[uMAX_QUAD_SIZE];
	glGenBuffers(uMAX_QUAD_SIZE, m_tBufferVBO);
	m_tVBOs.reserve(uMAX_QUAD_SIZE);

	//EBO
	m_tBufferEBO = new TEBO[uMAX_QUAD_SIZE];
	glGenBuffers(uMAX_QUAD_SIZE, m_tBufferEBO);
	m_tEBOs.reserve(uMAX_QUAD_SIZE);

	//Quad
	m_tBufferQuad = new SQuad[uMAX_QUAD_SIZE];
	m_tQuads.reserve(uMAX_QUAD_SIZE);
	m_tQuadsToDraw.reserve(uMAX_QUAD_SIZE);
	m_tPersistentQuadsToDraw.reserve(uMAX_QUAD_SIZE);
	
	TVAO* pVAO = m_tBufferVAO;
	TVBO* pVBO = m_tBufferVBO;
	TEBO* pEBO = m_tBufferEBO;
	SQuad* pQuad = m_tBufferQuad;
	for(unsigned int i = 0; i < uMAX_QUAD_SIZE; ++i)
	{
		m_tVAOs.emplace_back(pVAO);
		m_tVBOs.emplace_back(pVBO);
		m_tEBOs.emplace_back(pEBO);
		m_tQuads.emplace_back(pQuad);
		++pVAO;
		++pVBO;
		++pEBO;
		++pQuad;
	}

	glEnable(GL_BLEND);
	glBlendEquation(GL_FUNC_ADD);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	LoadAllShaders();

	m_pDefaultTexture = LoadTexture(GetDefaultTextureFilePath());
	m_bDrawPriorityIsDirty = true;

	return true;
}

/// ----------------------------------------

void CRenderEngine::DeleteWindow()
{
	UnloadTexture(m_pDefaultTexture);

	UnloadAllShaders();

	m_tQuads.clear();
	m_tEBOs.clear();
	m_tVBOs.clear();
	m_tVAOs.clear();

	glDeleteBuffers(uMAX_QUAD_SIZE, m_tBufferEBO);
	glDeleteBuffers(uMAX_QUAD_SIZE, m_tBufferVBO);
	glDeleteVertexArrays(uMAX_QUAD_SIZE, m_tBufferVAO);

	delete[] m_tBufferQuad;
	m_tBufferQuad = nullptr;
	delete[] m_tBufferEBO;
	m_tBufferEBO = nullptr;
	delete[] m_tBufferVBO;
	m_tBufferVBO = nullptr;
	delete[] m_tBufferVAO;
	m_tBufferVAO = nullptr;

	glfwTerminate();
	m_pWindow = nullptr;
}

void CRenderEngine::SetWindowSize(const glm::vec2& _vWindowSize)
{
	m_vWindowSize = _vWindowSize;
	m_mProjection = glm::ortho(0.f, m_vWindowSize.x, 0.f, m_vWindowSize.y, m_fNear, m_fFar);
}

/// ----------------------------------------

void CRenderEngine::RenderFrame()
{
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	m_mView = glm::mat4(1.0f);
	m_mView = glm::lookAt(m_vCameraPos, m_vCameraPos + glm::vec3(0.f, 0.f, -1.f), glm::vec3(0.f, 1.f, 0.f));

	// CLEAR BUFFERS
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	glClear(GL_DEPTH_BUFFER_BIT);

	//BEGIN DRAW CALLS

	if (m_bDrawPriorityIsDirty)
	{
		m_bDrawPriorityIsDirty = false;
		sort(m_tPersistentQuadsToDraw.begin(), m_tPersistentQuadsToDraw.end(), [](const SQuad* _lhs, const SQuad* _rhs) { return _lhs->iDrawPriority < _rhs->iDrawPriority; });
	}
	for (SQuad* pQuad : m_tPersistentQuadsToDraw)
	{
		if (pQuad)
		{
			pQuad->DrawQuad();
		}
	}

	for (SQuad * pQuad : m_tQuadsToDraw)
	{
		if (pQuad)
		{
			pQuad->DrawQuad();
			pQuad->CleanQuad();
			ReleaseQuad(pQuad);
		}
	}

	m_tQuadsToDraw.clear();

	//END DRAW CALLS

	// SHOW FRAME BUFFERS
	glfwSwapBuffers(CRenderEngine::GetInstance()->GetWindow());
}

/// ----------------------------------------

TVAO* CRenderEngine::GetAvailableVAO()
{
	TVAO* pRet = m_tVAOs.size() > 0u ? m_tVAOs[m_tVAOs.size() - 1u] : nullptr;
	if(pRet)
	{ 
		m_tVAOs.pop_back();
	}
	return pRet;
}

/// ----------------------------------------

void CRenderEngine::ReleaseVAO(TVAO*& _pVAO_)
{
	if (_pVAO_)
	{
		m_tVAOs.emplace_back(_pVAO_);
		_pVAO_ = nullptr;
	}
}

/// ----------------------------------------

TVBO* CRenderEngine::GetAvailableVBO()
{
	TVBO* pRet = m_tVBOs.size() > 0u ? m_tVBOs[m_tVBOs.size() - 1u] : nullptr;
	if (pRet)
	{
		m_tVBOs.pop_back();
	}
	return pRet;
}

/// ----------------------------------------

void CRenderEngine::ReleaseVBO(TVBO*& _pVBO_)
{
	if (_pVBO_)
	{
		m_tVBOs.emplace_back(_pVBO_);
		_pVBO_ = nullptr;
	}
}

/// ----------------------------------------

TEBO* CRenderEngine::GetAvailableEBO()
{
	TEBO* pRet = m_tEBOs.size() > 0u ? m_tEBOs[m_tEBOs.size() - 1u] : nullptr;
	if (pRet)
	{
		m_tEBOs.pop_back();
	}
	return pRet;
}

/// ----------------------------------------

void CRenderEngine::ReleaseEBO(TEBO*& _pEBO_)
{
	if (_pEBO_)
	{
		m_tEBOs.emplace_back(_pEBO_);
		_pEBO_ = nullptr;
	}
}

/// ----------------------------------------

SQuad* CRenderEngine::GetAvailableQuad()
{
	SQuad* pRet = m_tQuads.size() > 0u ? m_tQuads[m_tQuads.size() - 1u] : nullptr;
	if (pRet)
	{
		m_tQuads.pop_back();
	}
	return pRet;
}

/// ----------------------------------------

void CRenderEngine::ReleaseQuad(SQuad*& _pQuad_)
{
	if (_pQuad_)
	{
		m_tQuads.emplace_back(_pQuad_);
		_pQuad_ = nullptr;
	}
}

/// ----------------------------------------

void CRenderEngine::DrawQuad(const glm::vec2& _vPos, const glm::vec2& _vPivot, const glm::vec2& _vSize, const glm::vec4& _vUVs, float _fRotZ, const glm::vec4& _cColor /*= glm::vec4(1.f, 1.f, 1.f, 1.f)*/, CTexture* _pTexture /*= nullptr*/, CShader* _pShader /*= nullptr*/)
{
	SQuad* pQuad = GetAvailableQuad();
	if (pQuad)
	{
		pQuad->ConfigureQuad(_vPos, _vPivot, _vSize, _vUVs, _fRotZ, _cColor, _pTexture, _pShader);
		m_tQuadsToDraw.emplace_back(pQuad);
	}
}

/// ----------------------------------------

void CRenderEngine::AddPersistentQuad(SQuad* _pQuad)
{
	for (SQuad* pQuad : m_tPersistentQuadsToDraw)
	{
		if (pQuad == _pQuad)
		{
			return;
		}
	}


	if (m_tPersistentQuadsToDraw.size() > 0u && m_tPersistentQuadsToDraw[m_tPersistentQuadsToDraw.size() - 1u]->iDrawPriority > _pQuad->iDrawPriority)
	{
		SetDrawPriorityDirty();
	}

	m_tPersistentQuadsToDraw.emplace_back(_pQuad);
}

/// ----------------------------------------

void CRenderEngine::RemovePersistentQuad(SQuad* _pQuad)
{
	std::vector<SQuad*>::iterator it = m_tPersistentQuadsToDraw.begin();
	for (;it != m_tPersistentQuadsToDraw.end(); ++it)
	{
		if (*it == _pQuad)
		{
			m_tPersistentQuadsToDraw.erase(it);
			break;
		}
	}
}

/// ----------------------------------------

CShader* CRenderEngine::GetShader(const std::string& _sShaderName)
{
	return m_tShaders[_sShaderName];
}

/// ----------------------------------------

CShader* CRenderEngine::GetDefaultShader()
{
	return m_pDefaultShader;
}

/// ----------------------------------------

const std::string& CRenderEngine::GetDefaultShaderID() const
{
	return RenderEngineUtils::sDEFAULT_SHADER_ID;
}

/// ----------------------------------------

CTexture* CRenderEngine::LoadTexture(const std::string& _sTextureFilePath)
{
	SSharedTexture* pSharedTexture = &m_tTextures[_sTextureFilePath];
	if (pSharedTexture->pTexture)
	{
		pSharedTexture->IncNumReferences();
		return pSharedTexture->pTexture;
	}
	else 
	{
		bool bHasAlpha = strstr(_sTextureFilePath.c_str(), ".png") != nullptr;
		CTexture* pNewTexture = new CTexture(_sTextureFilePath.c_str(), bHasAlpha);
		if (pNewTexture->IsValid())
		{
			pSharedTexture->pTexture = pNewTexture;
			pSharedTexture->uNumReferences = 1u;
			return pNewTexture;
		}
		else
		{
			delete pNewTexture;
			return nullptr;
		}
	}
}

/// ----------------------------------------

void CRenderEngine::UnloadTexture(CTexture* _pTexture)
{
	if (_pTexture)
	{
		SSharedTexture* pSharedTexture = &m_tTextures[_pTexture->GetFilePath()];
		if (pSharedTexture->pTexture)
		{
			pSharedTexture->Delete();
			if (pSharedTexture->uNumReferences == 0u)
			{
				std::map<std::string, SSharedTexture>::iterator it = m_tTextures.find(_pTexture->GetFilePath());
				delete pSharedTexture->pTexture;
				pSharedTexture->pTexture = nullptr;
				if (it != m_tTextures.end())
				{
					m_tTextures.erase(it);
				}
			}
		}
	}
}

/// ----------------------------------------

const std::string& CRenderEngine::GetDefaultTextureFilePath() const
{
	return RenderEngineUtils::sDEFAULT_TEXTURE_FILE_PATH;
}

/// ----------------------------------------

void CRenderEngine::LoadAllShaders()
{
	CShader* pBaseTextureShader = new CShader("shaders/vertex_shader.glsl", "shaders/fragment_shader.glsl");
	pBaseTextureShader->Use();
	pBaseTextureShader->SetInt("texture1", 0);

	m_tShaders.emplace(GetDefaultShaderID(), pBaseTextureShader);
	
	m_pDefaultShader = pBaseTextureShader;

	//LOAD OTHERS BELOW
}

/// ----------------------------------------

void CRenderEngine::UnloadAllShaders()
{
	std::map<std::string, CShader*>::iterator it = m_tShaders.begin();
	for (;it != m_tShaders.end(); ++it)
	{
		delete it->second;
		it->second = nullptr;
	}

	m_tShaders.clear();
}

/// ----------------------------------------

void SQuad::ConfigureQuad(const glm::vec2& _vPos, const glm::vec2& _vPivot, const glm::vec2& _vSize, const glm::vec4& _vUVs, float _fRotZ, const glm::vec4& _cColor /*= glm::vec4(1.f, 1.f, 1.f, 1.f)*/, CTexture* _pTexture /*= nullptr*/, CShader* _pShader /*= nullptr*/)
{
	//Pedirle al Render Engine VAO, VBO y EBO
	if (!pVAO)
	{
		pVAO = CRenderEngine::GetInstance()->GetAvailableVAO();
	}
	if (!pVBO)
	{
		pVBO = CRenderEngine::GetInstance()->GetAvailableVBO();
	}
	if (!pEBO)
	{
		pEBO = CRenderEngine::GetInstance()->GetAvailableEBO();
	}

	if (pVAO && pVBO && pEBO)
	{
		glm::vec3 vTR, vBR, vTL, vBL = glm::vec3(0.f);
		float fRight = _vSize.x;
		float fLeft = 0.f;
		
		float fTop = _vSize.y;
		float fBot = 0.f;

		vTR.x = fRight;
		vTR.y = fTop;

		vBR.x = fRight;
		vBR.y = fBot;

		vTL.x = fLeft;
		vTL.y = fTop;

		vBL.x = fLeft;
		vBL.y = fBot;

		SVertex tVertices[4] =
		{
			SVertex(vTR, glm::vec2(_vUVs.z, _vUVs.w)),
			SVertex(vBR, glm::vec2(_vUVs.z, _vUVs.y)),
			SVertex(vTL, glm::vec2(_vUVs.x, _vUVs.w)),
			SVertex(vBL, glm::vec2(_vUVs.x, _vUVs.y))
		};

		vPos = _vPos;
		vPivot = _vPivot;
		vSize = _vSize;
		fRotZ = _fRotZ;
		pShader = _pShader ? _pShader : CRenderEngine::GetInstance()->GetDefaultShader();
		pTexture = _pTexture ? _pTexture : CRenderEngine::GetInstance()->GetDefaultTexture();
		cColor = _cColor;

		glBindVertexArray(*pVAO);
		glBindBuffer(GL_ARRAY_BUFFER, *pVBO);
		glBufferData(GL_ARRAY_BUFFER, RenderEngineUtils::uSIZE_OF_QUAD_VERTICES, tVertices, GL_DYNAMIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, RenderEngineUtils::uSIZE_STRIDE_QUAD_VERTICES, (void*)0);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, RenderEngineUtils::uSIZE_STRIDE_QUAD_VERTICES, (void*)RenderEngineUtils::uSIZE_START_QUAD_UVS);
		glEnableVertexAttribArray(1);
		
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *pEBO);

		glBufferData(GL_ELEMENT_ARRAY_BUFFER, RenderEngineUtils::uSIZE_OF_QUAD_INDICES, RenderEngineUtils::tQuadIndices, GL_DYNAMIC_DRAW);

		glBindVertexArray(0);

	}
	else
	{
		CleanQuad();
	}
}

/// ----------------------------------------

void SQuad::DrawQuad()
{
	if (pVAO && pVBO && pEBO && pShader && pTexture)
	{
		pShader->Use();

		glm::mat4 mModel(1.0f);
		mModel = glm::translate(mModel, glm::vec3(vPos, 0.f));
		mModel = glm::rotate(mModel, glm::radians(fRotZ), glm::vec3(0.f, 0.f, 1.f));
		glm::vec2 vPivotTranslation(vPivot);
		vPivotTranslation.x *= -vSize.x;
		vPivotTranslation.y *= -vSize.y;
		mModel = glm::translate(mModel, glm::vec3(vPivotTranslation, 0.f));

		pShader->SetMatrix("mModel", mModel);
		pShader->SetMatrix("mView", CRenderEngine::GetInstance()->GetViewMatrix());
		pShader->SetMatrix("mProjection", CRenderEngine::GetInstance()->GetProjectionMatrix());
		pShader->SetVec4("vBaseColor", cColor.r, cColor.g, cColor.b, cColor.a);
	
		glActiveTexture(GL_TEXTURE0); // activate the texture unit first before binding texture
		glBindTexture(GL_TEXTURE_2D, pTexture->GetGLID());
	
		glBindVertexArray(*pVAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	}
}

/// ----------------------------------------

void SQuad::CleanQuad()
{
	if (pVAO)
	{
		CRenderEngine::GetInstance()->ReleaseVAO(pVAO);
	}
	if (pVBO)
	{
		CRenderEngine::GetInstance()->ReleaseVBO(pVBO);
	}
	if (pEBO)
	{
		CRenderEngine::GetInstance()->ReleaseEBO(pEBO);
	}

	if (pShader)
	{
		pShader = nullptr;
	}
	if (pTexture)
	{
		pTexture = nullptr;
	}

}

/// ----------------------------------------

void CRenderEngine::SSharedTexture::IncNumReferences()
{
	++uNumReferences;
}

/// ----------------------------------------

void CRenderEngine::SSharedTexture::Delete()
{
	if (uNumReferences > 0u)
	{
		--uNumReferences;
	}
}

/// ----------------------------------------