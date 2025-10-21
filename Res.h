#pragma once

#include "WinHead.h"

namespace MAUI
{
	class Resource
	{
	public:
		Resource(HMODULE hModule, ResourceName res, ResourceType type);
		~Resource();

		Resource(Resource&&) = default;

		DWORD getSize() { return size; }
		LPVOID getData() { return data; }

	private:
		HRSRC resourceHandle;
		LPVOID data;
		DWORD size;
		HGLOBAL dataHandle;
	};
}