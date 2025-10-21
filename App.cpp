#include <thread>
#include "App.h"
#include "Text.h"
#include "Button.h"
#include "Animation.h"
#include "Mouse.h"
#include "RenderTarget.h"
#include "TextInput.h"
#include "Coordinate.h"
#include "ShellScalingApi.h"

#pragma comment(lib, "shcore.lib")

// App constructor:
App::App(HINSTANCE hInstance, PCTSTR szAppName) :
	hInstance{hInstance},
	szAppName{szAppName},
	graphics{new Graphics()},
	root{ window.get(), D2D1::ColorF::NavajoWhite, this}
{
	WNDCLASS wndclass;
	ATOM atom;
	// Register window class:

	wndclass.style = CS_HREDRAW | CS_VREDRAW;
	wndclass.lpfnWndProc = WndProc;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.hInstance = hInstance;
	wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wndclass.hCursor = NULL;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wndclass.lpszMenuName = NULL;
	wndclass.lpszClassName = szAppName;

	atom = RegisterClass(&wndclass);
	if (!atom)
	{
		WINTHROW
	}
}

// WndProc for App:
LRESULT CALLBACK App::WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	static App* pApp;

	try {
		switch (Msg)
		{
		case WM_CREATE:
			// Extract app from creation parameters when first created:
			if (!pApp)
			{
				CREATESTRUCT* pCreateStruct = (CREATESTRUCT*)lParam;
				pApp = (App*)pCreateStruct->lpCreateParams;
			}
			// Create window class
			pApp->window.reset(new Window(hWnd));

			// Create graphics class
			pApp->graphics->initialise(pApp->window.get());

			pApp->graphics->prepareToRender(&pApp->root);

			pApp->mouse.init(hWnd, &pApp->root);
			pApp->mouse.setCursor(MAUI::Mouse::Type::Arrow);
			pApp->keyboard.init(&pApp->root);
			break;

		/*case WM_DISPLAYCHANGE:
			InvalidateRect(hWnd, NULL, FALSE);
			pApp->graphics.reset();
			break;*/

		case WM_DPICHANGED:
		{
			if (GetDpiAwarenessContextForProcess(NULL) == DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)
				MessageBox(NULL, TEXT("ok"), TEXT("caption"), MB_OK);

			// Update dpi scale
			pApp->setDpi(static_cast<float>(HIWORD(wParam)));

			// Set to the new suggested scale
			RECT newRect = *(RECT*)lParam;
			BOOL r = SetWindowPos(
				hWnd,
				HWND_TOP,
				newRect.left,
				newRect.top,
				newRect.right - newRect.left,
				newRect.bottom - newRect.top,
				SWP_SHOWWINDOW
			);
			if (!r) WINTHROW;
			break;
		}

		case WM_MOVE:
			MAUI::AnimationManager::getInstance().update(); // stop wm_move blocking animations
			pApp->render();
			break;

		case WM_SIZE:
		{
			// Resize the render target
			pApp->graphics->resize();
			// Update the size of all the widgets
			const Coordinate width{pApp, static_cast<float>(LOWORD(lParam)), static_cast<float>(HIWORD(lParam)) };
			const MAUI::Size newSize = { width.dipX, width.dipY };
			pApp->root.updateAvailableSize(newSize);
			break;
		}

		case WM_PAINT:
			MAUI::AnimationManager::getInstance().update();
			pApp->render();
			ValidateRect(hWnd, NULL);
			break;

		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		case WM_KEYDOWN:
		{
			pApp->keyboard.keyDown(wParam, lParam);
			break;
		}

		case WM_CHAR:
			pApp->keyboard.character(wParam, lParam);
			break;

		case WM_KEYUP:
			pApp->keyboard.keyUp(wParam, lParam);
			break;
		
		case WM_MOUSEMOVE:
		{
			Coordinate c{ pApp, static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)) };
			pApp->mouse.mouseMove(c);
			//pApp->root.sendMessage(&msg);
			break;
		}

		case WM_LBUTTONDOWN:
		{
			pApp->mouse.leftMouseDown();
			break;
		}

		case WM_LBUTTONUP:
		{
			pApp->mouse.leftMouseUp();
			break;
		}

		case WM_MOUSELEAVE:
			pApp->mouse.mouseLeave();
			break;

		default:
			return DefWindowProc(hWnd, Msg, wParam, lParam);
		}
		return 0;
	}
	catch (Exception& e)
	{
		// change wndproc to defwndproc to avoid future errors
		SetWindowLongPtr(hWnd, GWLP_WNDPROC, (LONG_PTR)DefWindowProcW);
		e.displayErrorBox();
		exit(-1);
		//PostQuitMessage(-1);
	}
	catch (...)
	{
		MessageBox(NULL, TEXT("An unknown error occurred"), TEXT("Error"), MB_ICONERROR);
		exit(-1);
		//PostQuitMessage(-1);
	}
	//PostQuitMessage(-1);
}

// Start app and run message loop:
LRESULT App::start()
{
	MSG msg;
	BOOL eCode;
	HWND hWnd;
	BOOL r;

	try {
		// set DPI awareness (troubleshooting)
		r = SetProcessDpiAwarenessContext(
			DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
		);

		if (!r) WINTHROW;

		// Create and show window
		hWnd = CreateWindow(
			szAppName,
			TEXT("Hello, World!"),
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			NULL,
			NULL,
			hInstance,
			(LPVOID)this
		);

		if (!hWnd)
		{
			WINTHROW
		}

		// Get initial dpi scale
		dpiScale = static_cast<float>(USER_DEFAULT_SCREEN_DPI) / static_cast<float>(GetDpiForWindow(hWnd));

		ShowWindow(hWnd, SW_SHOWDEFAULT);
		eCode = UpdateWindow(hWnd);
		if (!eCode)
		{
			WINTHROW
		}
	}
	catch (Exception& e)
	{
		e.displayErrorBox();
		return -1;
	}
	catch (...)
	{
		MessageBox(NULL, TEXT("An unknown error occurred during window creation"), TEXT("Error"), MB_ICONERROR);
	}

	// Run message loop
	try
	{
		// Create and start UI thread
		MAUI::UIThread uithread{ this };
		uithread.start();

		while (true)
		{
			if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
			{
				TranslateMessage(&msg);
				lock.lock();
				DispatchMessage(&msg);
				lock.unlock();
			}
			else if (msg.message == WM_QUIT)
			{
				return msg.wParam;
			}
		}
	}
	catch (Exception& e)
	{
		e.displayErrorBox();
		return -1;
	}
	catch (...)
	{
		MessageBox(NULL, TEXT("An unknown error occurred"), TEXT("Error"), MB_ICONERROR);
		return -1;
	}
	return msg.wParam;
}

void App::setLayout(MLayout_* l)
{
	MAUI::Layout* layout = dynamic_cast<MAUI::Layout*>(l);
	root.setLayout(layout);
	if (window) root.updateAvailableSize(window->getSizeDIP());
}

float App::getDpiScale()
{
	return dpiScale;
}

void App::setDpi(const float& dpi)
{
	dpiScale = static_cast<float>(USER_DEFAULT_SCREEN_DPI) /dpi;
	graphics->setDPI(dpi);
}

void App::render()
{
	HRESULT hr = E_FAIL;

	graphics->prepareToRender(&root);
	
	//Begin and end draw and give to root node
	MAUI::RenderTarget pTarget{ graphics->getTarget() }; // RenderTarget automatically releases for us
	
	root.draw(pTarget);
}
