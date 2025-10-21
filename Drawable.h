#pragma once
#include "WinHead.h"
#include "DeviceDependentResource.h"

namespace MAUI
{
	class Drawable : public DeviceDependentResource
	{
	public:
		virtual ~Drawable() {}
		
		void draw(const RenderTarget& renderTarget)
		{
			createDeviceDependentResources(renderTarget);
			privDraw(renderTarget);
		}
	protected:
		virtual void privDraw(const RenderTarget& renderTarget) = 0;		
	};
}