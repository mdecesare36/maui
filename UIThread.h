#pragma once

#include "Animation.h"
#include "WinHead.h"

class App;

namespace MAUI
{
	class UIThread
	{
	public:
		UIThread(App* app);
		~UIThread();
		void start();

	private:
		App* app;
		HANDLE thread = nullptr;

		static DWORD WINAPI ThreadProc(_In_ LPVOID param);
	};
}