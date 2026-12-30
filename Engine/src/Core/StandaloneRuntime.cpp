#include <memory>

#include "StandaloneRuntime.h"

#include "Core/AssetSystem.h"

#include "ECS/Components.h"
#include "Input/InputSystem.h"

#include "Platform/Linux/OpenGL/Renderer.h"
#include "Render/IRenderer.h"

namespace Sauce
{
	StandaloneRuntime::StandaloneRuntime()
		: inputSystem(std::make_shared<InputSystem>())
	{
		#if defined(_WIN32)
		    // Windows
			#error "windows not supported"
		#elif defined(__APPLE__) && defined(__MACH__)
		    // macOS
			#error "apple not supported"
		#elif defined(__linux__)
			renderer = std::make_shared<Linux::GLRenderer>();
		#else
		    #error "Unsupported platform"
		#endif

		m_BeginTime = renderer->GetTime();
        m_EndTime = renderer->GetTime();
        deltaTime = -1.0f;
	}

	StandaloneRuntime::~StandaloneRuntime()
	{

	}

	void StandaloneRuntime::InitAssetSystem()
	{
	    assetSystem = std::make_shared<AssetSystem>();
	}

	void StandaloneRuntime::RefreshCamSize(const Camera &camera)
	{
	    auto &cam = *camera.cam;
	    if(cam.IsAdjustable)
		{
		    float width = renderer->GetWinWidth(), height = renderer->GetWinHeight();
		    if(cam.Width != width)
			{
			    cam.Width = width;
			}
			if(cam.Height != height)
			{
			    cam.Height = height;
			}
		}
	}

	Camera StandaloneRuntime::GetNewDefaultCam()
	{
	    Camera cam;
		cam.cam = new CameraComponent();
		cam.cam->IsMain = true;

		cam.transform = new TransformComponent();
		cam.transform->Rotation = {0, 0, 1};
		return cam;
	}

	void StandaloneRuntime::DeleteCam(const Camera &cam)
	{
	    delete cam.cam;
	    delete cam.transform;
	}

	void StandaloneRuntime::BeginFrame()
	{
	    renderer->PollEvents();
		inputSystem->BeginFrame();

	}

	void StandaloneRuntime::EndFrame()
	{
	    inputSystem->EndFrame();

		m_EndTime = renderer->GetTime();
        deltaTime = m_EndTime - m_BeginTime;
        m_BeginTime = m_EndTime;
	}
}
