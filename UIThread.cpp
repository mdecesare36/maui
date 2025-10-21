#include "UIThread.h"
#include "Exception.h"
#include "App.h"

namespace MAUI
{
	UIThread::UIThread(App* app)
		: app{ app }
	{

	}

	UIThread::~UIThread()
	{
		TerminateThread(thread, 0);
	}

	void UIThread::start()
	{
		thread = CreateThread(
			NULL,			// No child processes can inherit ui thread
			0,				// use default stack size
			ThreadProc,
			(LPVOID)app,	// parameter to threadproc
			0,				// no creation parameters
			NULL			// don't need the thread id
		);

		if (!thread)
		{
			WINTHROW;
		}

		// Set the right priority
		BOOL res = SetThreadPriority(thread, THREAD_PRIORITY_BELOW_NORMAL);
		if (!res)
		{
			WINTHROW;
		}
	}

	DWORD WINAPI UIThread::ThreadProc(_In_ LPVOID param)
	{
		// param is pointer to app
		App* pApp = (App*)param;
			MAUI::AnimationManager& animation = MAUI::AnimationManager::getInstance();
			std::mutex& lock = pApp->getLock();
			while (true)
			{
				lock.lock();
				pApp->render();
				lock.unlock();

				lock.lock();
				animation.update();
				lock.unlock();
				Sleep(1);
			}
	}
}