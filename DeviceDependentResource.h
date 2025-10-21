#pragma once
#include "WinHead.h"
#include <vector>
#include "RenderTarget.h"

namespace MAUI
{
	class DeviceDependentResource
	{
	public:
		void createDeviceDependentResources(const RenderTarget& pTarget)
		{
			for (DeviceDependentResource* d : children)
				d->createDeviceDependentResources(pTarget);
			if (validResources) return;			
			privCreateDeviceDependentResources(pTarget);
			validResources = true;
		}
		virtual ~DeviceDependentResource() {}
		DeviceDependentResource() = default;
		DeviceDependentResource(DeviceDependentResource&) = delete;
		DeviceDependentResource operator=(DeviceDependentResource&) = delete;

		virtual void invalidateResources()
		{
			validResources = false;
			for (DeviceDependentResource* d : children)
				d->invalidateResources();
		}
		bool resourcesValid() { return validResources; }

	protected:
		void addChildResource(DeviceDependentResource* d) { children.push_back(d); }

	private:
		virtual void privCreateDeviceDependentResources(const RenderTarget& target) = 0;
		bool validResources = false;
		std::vector<DeviceDependentResource*> children;
	};
}