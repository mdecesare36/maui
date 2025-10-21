#include "Main.h"
#include "App.h"

#include "Text.h"
#include "Button.h"
#include "RowLayout.h"
#include "ColumnLayout.h"
#include "TextInput.h"
#include "WinHead.h"
#include "Image.h"

using namespace MAUI;

int WINAPI DllMain(HINSTANCE hInstance, DWORD fdwReason, PVOID pvReserved)
{
	return TRUE;
}

MApp_* __stdcall createApp(HINSTANCE hInstance, PCTSTR szAppName, MLayout_* layout)
{
	auto app = new App(hInstance, szAppName);
	app->setLayout(layout);
	return app;
}

EXPORT MLayout_* WINAPI createRowLayout()
{
	return new MAUI::RowLayout();
}

EXPORT MLayout_* WINAPI createDynamicRowLayout(const float& padding)
{
	return new MAUI::DynamicRowLayout(padding);
}

EXPORT MLayout_* WINAPI createColumnLayout()
{
	return new MAUI::ColumnLayout();
}

EXPORT MLayout_* WINAPI createDynamicColumnLayout(const float& padding)
{
	return new MAUI::DynamicColumnLayout(padding);
}

EXPORT MText_* WINAPI createText(PCTSTR content, float fontSize)
{
	return new MAUI::Text(content, MAUI::Text::Format::TextDefault(fontSize));
}

EXPORT MButton_* WINAPI createButton(buttonAction_t* onPress, buttonAction_t* onRelease, void* state, PCTSTR label, float padding, const Colour& bgColour, const Colour& textColour, float radPercent)
{
	return new MAUI::RoundedSolidRectangleButton(onPress, onRelease, state, label, padding, bgColour, textColour, radPercent);
}

EXPORT MTextInput_* WINAPI createTextInput() {
	return new MAUI::TextInput(std::wstring(), MAUI::Text::Format::TextDefault(14.0f));
}

EXPORT MImagePng_* WINAPI createImagePng(ResourceName nm, const Size& sz)
{
	return new MAUI::ImagePng(nm, sz);
}