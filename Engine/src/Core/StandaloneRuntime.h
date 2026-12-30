//noincludeformat

#include <memory>

#include "Core/AssetSystem.h"
#include "Render/IRenderer.h"
#include "Input/InputSystem.h"

namespace Sauce
{
	class StandaloneRuntime
	{
	public:
		std::shared_ptr<IRenderer> renderer;
		std::shared_ptr<InputSystem> inputSystem;
		std::shared_ptr<AssetSystem> assetSystem;

		float deltaTime;

		StandaloneRuntime();
		~StandaloneRuntime();

		void BeginFrame();
		void EndFrame();
		void InitAssetSystem();
		void RefreshCamSize(const Camera &camera);
		Camera GetNewDefaultCam();
		void DeleteCam(const Camera &cam);
	private:
        float m_BeginTime, m_EndTime;
	};
}
