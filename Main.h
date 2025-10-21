#pragma once
#include "WinHead.h"
#include "Colour.h"
#include <memory>

#ifdef __cplusplus
#define EXPORT extern "C" __declspec (dllexport)
#else
#define EXPORT __declspec (dllexport)
#endif

template <class T>
struct MComponent
{
	template <class T>
	MComponent(T* c) : component{ c } { }

	MComponent() {}

	MComponent(const MComponent&) = delete;

	MComponent& operator=(const MComponent&) = delete;

	template <class T>
	MComponent& operator=(T* c)
	{
		component.reset(c);
		return *this;
	}

	operator T* () const { return component.get(); }

	operator bool() const { return component.get(); }

	T* operator->() const { return component.get(); }

	T* get() const { return component.get(); }

	std::unique_ptr<T> component;
};

interface MWidget_;
interface MLayout_;

interface MApp_
{
	virtual ~MApp_() {};
	virtual LRESULT start() PURE;
	virtual void setLayout(MLayout_* layout) PURE;
};

interface MWidget_
{
	virtual ~MWidget_() {}
};

interface MLayout_ : public MWidget_
{
	virtual void addChild(MWidget_* child) PURE;
};

interface MText_ : public MWidget_
{
	virtual ~MText_() {}
	virtual void setText(PCTSTR text) PURE;
};

interface MButton_ : public MWidget_
{
	virtual ~MButton_() {}
	virtual void setActive() PURE;
	virtual void setInactive() PURE;
};

interface MTextInput_ : public MWidget_
{
	virtual ~MTextInput_() {}
};

interface MImagePng_ : public MWidget_
{
	virtual ~MImagePng_() {}
};

typedef MComponent<MApp_> MApp;
typedef MComponent<MWidget_> MWidget;
typedef MComponent<MLayout_> MLayout;
typedef MComponent<MText_> MText;
typedef MComponent<MButton_> MButton;
typedef MComponent<MTextInput_> MTextInput;
typedef MComponent<MImagePng_> MImagePng;

EXPORT MApp_* WINAPI createApp(HINSTANCE hInstance, PCTSTR szAppName, MLayout_* layout);

EXPORT MLayout_* WINAPI createRowLayout();

EXPORT MLayout_* WINAPI createDynamicRowLayout(const float& padding);

EXPORT MLayout_* WINAPI createColumnLayout();

EXPORT MLayout_* WINAPI createDynamicColumnLayout(const float& padding);

EXPORT MText_* WINAPI createText(PCTSTR content, float fontSize);

EXPORT MTextInput_* WINAPI createTextInput();

EXPORT MImagePng_* WINAPI createImagePng(ResourceName nm, const MAUI::Size& sz);

typedef void buttonAction_t(MButton_* b, void* aux);

EXPORT MButton_* WINAPI createButton(buttonAction_t* onPress,
	buttonAction_t* onRelease,
	void* state,
	PCTSTR label,
	float padding,
	const Colour& bgColour = D2D1::ColorF::White,
	const Colour& textColour = D2D1::ColorF::Black,
	float radPercent = 0.5f);