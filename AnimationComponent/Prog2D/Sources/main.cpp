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
  CRenderEngine::Initialize();
  bool bOpenedWindow = CRenderEngine::GetInstance()->InitWindow(glm::vec2(800.f, 600.f));
  if (!bOpenedWindow)
  {
    std::cout << "Failed to open window!\n";
  }

	CTexture* oTexture0 = CRenderEngine::GetInstance()->LoadTexture("Textures/cat.jpg");

//   CTexture oTexture2("", false);
// 
//   unsigned int uLightMap;
// 	glGenTextures(1, &uLightMap);
// 
// 	glBindTexture(GL_TEXTURE_2D, uLightMap);
// 
// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
// 
// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
// 	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
// 
// 	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
// 
//   const unsigned int uWidth = 400u;
//   const unsigned int uHeight = 300u;
// 
//   glm::vec4* tImage = new glm::vec4[uWidth * uHeight];
//   
//   glm::vec4 vBlack(0.f, 0.f, 0.f, 1.f);
//   glm::vec4 vWhite(0.f, 0.f, 0.f, 0.f);
// 
// 
//   // En Conjunto forman el color del primer pixel
//   
//   float fMaxDist = 100.f;
//   glm::vec2 vCenter(uWidth * 0.5f, uHeight * 0.5f);
// 
//   for (unsigned int y = 0; y < uHeight; ++y)
//   {
//     for (unsigned int x = 0; x < uWidth; ++x)
//     {
//       unsigned int uPixelIndex = (y * uWidth + x) /** 4u*/;
// 
//       bool bWantsWhite = false;
//       glm::vec2 vPixel(static_cast<float>(x), static_cast<float>(y));
//       glm::vec2 vDirCenterPixel(vPixel - vCenter);
// 
//       float fDist = glm::length(vDirCenterPixel);
//       bWantsWhite = fDist <= fMaxDist;
// 
//       glm::vec4 vFinalColor = bWantsWhite ? vWhite : vBlack;
// 
//       if (bWantsWhite)
//       {
//         float fDelta = fDist / fMaxDist;
//         vFinalColor.a = fDelta;
//       }
// 
//       tImage[uPixelIndex] = vFinalColor;
//     }
//   }
// 
//   // RELLENAR EL ARRAY DE PIXELES DE LA IMAGEN
//   glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, uWidth, uHeight, 0, GL_RGBA, GL_FLOAT, tImage);
// 	glGenerateMipmap(GL_TEXTURE_2D);
// 
//   oTexture2.SetID(uLightMap);

  std::vector<CEntity*> m_tEntities;

  CEntity* pMainEntity = new CEntity;
  pMainEntity->SetPos(glm::vec2(CRenderEngine::GetInstance()->GetWindowSize().x * 0.51f, CRenderEngine::GetInstance()->GetWindowSize().y * (1.f - 25.f / 37.f)));
  m_tEntities.emplace_back(pMainEntity);
  CSpriteRenderComponent* pSpriteRenderComp = pMainEntity->AddComponent<CSpriteRenderComponent>();
  if (pSpriteRenderComp)
  {
		/*CSpriteRenderComponent*/
		pSpriteRenderComp->SetSize(glm::vec2(200.f, 210.f));
		pSpriteRenderComp->SetPivot(glm::vec2(0.5f, 0.5f));
		pSpriteRenderComp->SetUVs(glm::vec4(0.f, 0.f, 1.f, 1.f));
		pSpriteRenderComp->SetColor(glm::vec4(1.f, 0.f, 1.f, 1.f));
		//pSpriteRenderComp->SetShader();
		pSpriteRenderComp->SetTexture("Textures/bulbasaur.png");
    pSpriteRenderComp->SetDrawPriority(0);
  }

	CEntity* pBoxEntity = new CEntity;
	pBoxEntity->SetPos(glm::vec2(CRenderEngine::GetInstance()->GetWindowSize().x * 0.51f, CRenderEngine::GetInstance()->GetWindowSize().y * (1.f - 25.f / 37.f)));
	m_tEntities.emplace_back(pBoxEntity);
	CSpriteRenderComponent* pBoxSpriteRenderComp = pBoxEntity->AddComponent<CSpriteRenderComponent>();
	if (pBoxSpriteRenderComp)
	{
		/*CSpriteRenderComponent*/
		pBoxSpriteRenderComp->SetSize(glm::vec2(300.f, 300.f));
		pBoxSpriteRenderComp->SetPivot(glm::vec2(0.5f, 0.5f));
		pBoxSpriteRenderComp->SetUVs(glm::vec4(0.f, 0.f, 1.f, 1.f));
		pBoxSpriteRenderComp->SetColor(glm::vec4(1.f, 1.f, 1.f, 1.f));
		//pBoxSpriteRenderComp->SetShader();
		pBoxSpriteRenderComp->SetTexture("Textures/box.jpg");
    pBoxSpriteRenderComp->SetDrawPriority(-1);
	}

  for (CEntity* pEntity : m_tEntities)
  {
    pEntity->Configure();
  }
	for (CEntity* pEntity : m_tEntities)
	{
		pEntity->BeginPlay();
	}

  float fPrevTime = 0.f;
  float fAngle = 0.f;

  int iStartingPrio = pBoxSpriteRenderComp ? pBoxSpriteRenderComp->GetDrawPriority() : -1;
  int iOtherPrio = 1;
  bool bUsingStartingPrio = true;

  float fMaxTimer = 5.f;
  float fTimer = fMaxTimer;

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

    fTimer -= fTimeStep;
    if(fTimer <= 0.f)
    {
      bUsingStartingPrio = !bUsingStartingPrio;
      if (pBoxSpriteRenderComp)
      {
        pBoxSpriteRenderComp->SetDrawPriority(bUsingStartingPrio ? iStartingPrio : iOtherPrio);
      }
      fTimer = fMaxTimer;
    }

		for (CEntity* pEntity : m_tEntities)
		{
			pEntity->PostPhysicsUpdate(fTimeStep);
		}

    CRenderEngine::GetInstance()->DrawQuad(glm::vec2(400.f, 300.f), glm::vec2(0.5f, 0.5f), glm::vec2(100.f, 200.f), glm::vec4(0.f, 0.f, 1.f, 1.f), 0.f, glm::vec4(1.f, 1.f, 1.f, 1.f), oTexture0);
    fAngle += fTimeStep * 90.f;
    CRenderEngine::GetInstance()->DrawQuad(glm::vec2(700.f, 400.f), glm::vec2(0.5f, 0.5f), glm::vec2(100.f, 100.f), glm::vec4(0.f, 0.f, 1.f, 1.f), fAngle, glm::vec4(0.f, 0.f, 1.f, 1.f));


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
