// PruebasOGL.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <windows.h>
#include <vector>

#include "Render/RenderEngine.h"

#include "Render/Shader.h"
#include "Render/Texture.h"

#include "Core/Entity.h"
//#include "Core/Component.h"
//#include "Components/SpriteRenderComponent.h"

#include "External/stb_truetype_implementation.h"


bool bWireFrame = false;
bool bWireFramePressed = false;
void processInput(GLFWwindow* window, float _fTimeStep)
{
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
  {
    glfwSetWindowShouldClose(window, true);
  }

  if (!bWireFramePressed && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS)
  {
    bWireFrame = !bWireFrame;
    bWireFramePressed = true;
    if (bWireFrame)
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
  }
  else if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_RELEASE)
  {
    bWireFramePressed = false;
  }
}

int main()
{
#pragma region Fonts

    std::ifstream oFontFile("fonts/leadcoat.ttf", std::ios::binary);
	oFontFile.seekg(0, oFontFile.end);
	int iLength = static_cast<int>(oFontFile.tellg());
	oFontFile.seekg(0, oFontFile.beg);

	unsigned char* sFontBuffer = nullptr;

	if (iLength > 0)
	{
		sFontBuffer = new unsigned char[static_cast<unsigned int>(iLength)];
		oFontFile.read((char*)(sFontBuffer), iLength);
	}
	oFontFile.close();

	unsigned int fontAtlasWidth = 1024u;
	unsigned int fontAtlasHeigth = 1024u;

	// Buffer de los alpha de las letras
	unsigned char* sAtlasBitmap = new unsigned char[fontAtlasWidth * fontAtlasHeigth];

	stbtt_pack_context sPackContext;

	stbtt_PackBegin(&sPackContext, sAtlasBitmap, fontAtlasWidth, fontAtlasHeigth, 0, 1, nullptr);

	float fontSize = 64.f;
	const uint32_t firstCharASCII = 32;
	const uint32_t includedCharsASCII = 95;

	stbtt_packedchar sPackedChars[includedCharsASCII];
	stbtt_aligned_quad sAlignedQuad[includedCharsASCII];

	stbtt_PackFontRange(&sPackContext, sFontBuffer, 0, fontSize, 
		firstCharASCII, includedCharsASCII, sPackedChars);

	stbtt_PackEnd(&sPackContext);

	for (unsigned int y = 0; y < fontAtlasHeigth / 2; ++y)
	{
		unsigned char* topRow = sAtlasBitmap + y * fontAtlasWidth;
		unsigned char* bottomRow = sAtlasBitmap + (fontAtlasHeigth - 1 - y) * fontAtlasWidth;
	
		std::swap_ranges(topRow, topRow + fontAtlasWidth, bottomRow);
	}

	for (unsigned int i = 0; i < includedCharsASCII; ++i)
	{
		float X, Y;
		stbtt_GetPackedQuad(sPackedChars, fontAtlasWidth, fontAtlasHeigth, i, &X, &Y, &sAlignedQuad[i], 0);

		std::swap(sAlignedQuad[i].t0, sAlignedQuad[i].t1);
		sAlignedQuad[i].t0 = 1.f - sAlignedQuad[i].t0;
		sAlignedQuad[i].t1 = 1.f - sAlignedQuad[i].t1;
	}

#pragma endregion

  int iValue = 0;

  CRenderEngine::Initialize();
  bool bOpenedWindow = CRenderEngine::GetInstance()->InitWindow(glm::vec2(800.f, 600.f));
  if (!bOpenedWindow)
  {
    std::cout << "Failed to open window!\n";
  }

  CTexture* oTexture0 = CRenderEngine::GetInstance()->LoadTexture("textures/cat.jpg");

  CTexture oTexture2("", false);

  unsigned int uFontTexture;
	glGenTextures(1, &uFontTexture);
 
	glBindTexture(GL_TEXTURE_2D, uFontTexture);
 
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
 
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
 
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	unsigned char* fontAtlasTexture = new unsigned char[fontAtlasWidth * fontAtlasHeigth * 4u];

	for (int i = 0; i < fontAtlasWidth * fontAtlasHeigth; ++i)
	{
		fontAtlasTexture[i * 4 + 0] = 255;
		fontAtlasTexture[i * 4 + 1] = 255;
		fontAtlasTexture[i * 4 + 2] = 255;
		fontAtlasTexture[i * 4 + 3] = sAtlasBitmap[i];
	}

	// // RELLENAR EL ARRAY DE PIXELES DE LA IMAGEN
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, fontAtlasWidth, fontAtlasHeigth,0, GL_RGBA, GL_UNSIGNED_BYTE, fontAtlasTexture);
	glGenerateMipmap(GL_TEXTURE_2D);

	oTexture2.SetGLID(uFontTexture);
 
  // const unsigned int uWidth = 400u;
  // const unsigned int uHeight = 300u;
  // 
  // glm::vec4 vBlack(0.f, 0.f, 0.f, 1.f);
  // glm::vec4 vWhite(0.f, 0.f, 0.f, 0.f);
  // // En Conjunto forman el color del primer pixel
  // 
  // float fMaxDist = 100.f;
  // glm::vec2 vCenter(uWidth * 0.5f, uHeight * 0.5f);
  // for (unsigned int y = 0; y < uHeight; ++y)
  // {
  //   for (unsigned int x = 0; x < uWidth; ++x)
  //   {
  //     unsigned int uPixelIndex = (y * uWidth + x) /** 4u*/;
  //     bool bWantsWhite = false;
  //     glm::vec2 vPixel(static_cast<float>(x), static_cast<float>(y));
  //     glm::vec2 vDirCenterPixel(vPixel - vCenter);
  //     float fDist = glm::length(vDirCenterPixel);
  //     bWantsWhite = fDist <= fMaxDist;
  //     glm::vec4 vFinalColor = bWantsWhite ? vWhite : vBlack;
  //     if (bWantsWhite)
  //     {
  //       float fDelta = fDist / fMaxDist;
  //       vFinalColor.a = fDelta;
  //     }
  //     tImage[uPixelIndex] = vFinalColor;
  //   }
  // }
  // oTexture2.SetID(uLightMap);

  std::vector<CEntity*> m_tEntities;

  CEntity* pMainEntity = new CEntity;
  pMainEntity->SetPos(glm::vec2(CRenderEngine::GetInstance()->GetWindowSize().x * 0.66f, CRenderEngine::GetInstance()->GetWindowSize().y * (1.f - 25.f / 37.f)));
  pMainEntity->Configure("entities/ethan/ethan.ed");

  m_tEntities.emplace_back(pMainEntity);
// 	CEntity* pBoxEntity = new CEntity;
// 	pBoxEntity->SetPos(glm::vec2(CRenderEngine::GetInstance()->GetWindowSize().x * 0.51f, CRenderEngine::GetInstance()->GetWindowSize().y * (1.f - 25.f / 37.f)));
// 	m_tEntities.emplace_back(pBoxEntity);
// 	CSpriteRenderComponent* pBoxSpriteRenderComp = pBoxEntity->AddComponent<CSpriteRenderComponent>();
// 	if (pBoxSpriteRenderComp)
// 	{
// 		/*CSpriteRenderComponent*/
// 		pBoxSpriteRenderComp->SetSize(glm::vec2(300.f, 300.f));
// 		pBoxSpriteRenderComp->SetPivot(glm::vec2(0.5f, 0.5f));
// 		pBoxSpriteRenderComp->SetUVs(glm::vec4(0.f, 0.f, 1.f, 1.f));
// 		pBoxSpriteRenderComp->SetColor(glm::vec4(1.f, 1.f, 1.f, 1.f));
// 		//pBoxSpriteRenderComp->SetShader();
// 		pBoxSpriteRenderComp->SetTexture("textures/box.jpg");
//     pBoxSpriteRenderComp->SetDrawPriority(-1);
// 	}

  
	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->BeginPlay();
	}

  float fPrevTime = 0.f;
  float fAngle = 0.f;

  while (!glfwWindowShouldClose(CRenderEngine::GetInstance()->GetWindow()))
  {
    float timeValue = static_cast<float>(glfwGetTime());
    float fTimeStep = timeValue - fPrevTime;
    if (fTimeStep > 0.1f)
    {
      fTimeStep = 0.1f;
    }
    processInput(CRenderEngine::GetInstance()->GetWindow(), fTimeStep);

    //UPDATE LOGICA
	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->PrePhysicsUpdate(fTimeStep);
	}

	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->PostPhysicsUpdate(fTimeStep);
	}

	//stbtt_packedchar* pPackedChar = &sPackedChars['A' - firstCharASCII];
	////typedef struct
	////{
	////	unsigned short x0, y0, x1, y1; // coordinates of bbox in bitmap
	////	float xoff, yoff, xadvance;
	////	float xoff2, yoff2;
	////}
	//stbtt_aligned_quad* pQuad = &sAlignedQuad['A' - firstCharASCII];
	////typedef struct
	////{
	////	float x0, y0, s0, t0; // top-left
	////	float x1, y1, s1, t1; // bottom-right
	////}

	float fAdvance = 0.f; ;
	std::string text = "Hello World!";
	glm::vec4 vColor = glm::vec4(0.0f, 0.267f, 0.800f, 1.0f);
	for (char ch : text)
	{
		stbtt_packedchar* pPackedChar = &sPackedChars[ch - firstCharASCII];
		stbtt_aligned_quad* pQuad = &sAlignedQuad[ch - firstCharASCII];

		glm::vec2 vSize = glm::vec2(pPackedChar->x1 - pPackedChar->x0, pPackedChar->y1 - pPackedChar->y0);
		CRenderEngine::GetInstance()->DrawQuad(glm::vec2(20.f + fAdvance, 300.f), glm::vec2(0.f, pPackedChar->yoff2 / vSize.y), vSize, 
			glm::vec4(pQuad->s0, pQuad->t0, pQuad->s1, pQuad->t1), 0.f, vColor, &oTexture2);
		fAdvance += pPackedChar->xadvance;
	}

    //RENDER FRAME
    CRenderEngine::GetInstance()->RenderFrame();

    //END FRAME
    glfwPollEvents();
    fPrevTime = timeValue;
  }

	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->EndPlay();
	}
	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->Delete();
	}

  CRenderEngine::GetInstance()->UnloadTexture(oTexture0);

  CRenderEngine::GetInstance()->DeleteWindow();
  CRenderEngine::Delete();
  return 0;
}
