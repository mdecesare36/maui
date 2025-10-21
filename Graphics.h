#pragma once

#include "WinHead.h"
#include "Exception.h"
#include "Window.h"
#include "Drawable.h"

class Graphics
{
public:
    Graphics();
    ~Graphics();

    void initialise(Window* w);
    void resize();
    void prepareToRender(MAUI::Drawable *root);
    void recreateTarget();
    ID2D1HwndRenderTarget* getTarget();
    void setDPI(float dpi);

private:
    Window* window;
    ID2D1Factory* m_pDirect2DFactory;
    ID2D1HwndRenderTarget* m_pHWndRenderTarget;

    void createHWndRenderTarget();
};

bool operator>(const MAUI::Size& a, const MAUI::Size& b);

bool operator>=(const MAUI::Size& a, const MAUI::Size& b);

bool operator==(const MAUI::Size& a, const MAUI::Size& b);