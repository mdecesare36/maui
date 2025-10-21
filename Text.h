#pragma once
#include "Widget.h"
#include <string>
#include "com_pointer.h"
#include "Rectangle.h"
#include "Brush.h"
#include "Exception.h"
#include "WinHead.h"

namespace MAUI
{
	class DWriteFactory
	{
	public:
		static IDWriteFactory* get();

	private:
		DWriteFactory();
		com_pointer<IDWriteFactory> pFactory;
	};

	struct Highlight
	{
		const Rectangle::OutlineFormat highlightOutline{ {0.1f, 0.25f, 0.3f, 1.0f}, 0.5f };
		SolidFillRectangle rect{ highlightColour, { 0.0f, 0.0f, 0.0f, 10.0f }, highlightOutline };

		static constexpr D2D1_COLOR_F highlightColour{ 0.18f, 0.9f, 0.98f, 0.5f };

		UINT32 startPos = 0;
		UINT32 length = 0;
	};
	
	class Text : public Widget, public MText_
	{
	public:

		struct Format
		{
			DWRITE_FONT_WEIGHT weight;
			DWRITE_FONT_STYLE style;
			DWRITE_FONT_STRETCH stretch;
			std::wstring font;
			float size;
			static Format TextDefault(float fontSize)
			{
				return
				{
					DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
					DWRITE_FONT_STRETCH_NORMAL, L"Segoe UI", fontSize
				};
			}

			static Format TextDefault(float fontSize, const std::wstring& font)
			{
				return
				{
					DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
					DWRITE_FONT_STRETCH_NORMAL, font, fontSize
				};
			}
		};

		class Layout
		{
		public:
			Layout(const std::wstring content, const Format& format, float maxWidth, float maxHeight);			
			IDWriteTextLayout* getLayout() { return pTextLayout.get(); }
			std::wstring getContent() { return content; }
            void setContent(const std::wstring& s);
			DWRITE_TEXT_METRICS getMetrics() const;
			void setFontSize(float sz);
			Size getSize();
			Size getSize(UINT32 noChars);
			Format getFormat() { return format; }
			UINT32 textPosHitTest(const Coordinate& c);
			UINT32 textPosHitTest(const Coordinate& c, BOOL* isTrailingHit);
			float xFromPos(const UINT32& p);
			std::vector<D2D1_RECT_F> getRectsFromTextRange(const UINT32& start, const UINT32& length);
			D2D1_RECT_F getCharacterRect(const UINT32& pos);

		private:
			com_pointer<IDWriteTextFormat> pTextFormat;
			com_pointer<IDWriteTextLayout> pTextLayout;
			std::wstring content;
			std::wstring font;

			Format format;
			float maxWidth, maxHeight;

			void createTextLayout(const std::wstring& content);
			void createTextFormat(const MAUI::Text::Format& format);
		};

		Text(const std::wstring content, const Format& format, Colour colour = D2D1::ColorF::Black , float maxWidth = 10000, float maxHeight = 0);
		void privCreateDeviceDependentResources(const MAUI::RenderTarget& renderTarget) override;
		void setFontSize(float newSize);
		void setSelectable(bool s) { selectable = s; }
		void setColour(const Colour& c);
		void setText(const std::wstring& text);
		virtual void setText(PCTSTR text) override;
		virtual void updateAvailableSize(const Size&) override { } // do nothing
		virtual void forEachChild(const std::function<void(Widget*)>& f) override {} // no children
		virtual bool mouseMove(const Coordinate& c);
		Format getFormat() { return layout.getFormat(); }
		void mouseEnter() override;
		void mouseLeave() override;
		virtual void endFocus() override;

		void setSelectionArea(const D2D1_RECT_F& area);
		void setSelection(UINT32 start, UINT32 length);
		void clearSelection() { hasSel = false; }
		UINT32 getCaretPositioning(const Coordinate& c);
		float getXFromCharacterPos(const UINT32& pos);
		void getSelection(UINT32* start, UINT32* length);
		bool hasSelection();


	private:
		Layout layout;
		SolidBrush brush;	

		bool selectable = false;
		bool hasSel = false;
		Highlight highlight;

		void privDraw(const MAUI::RenderTarget& renderTarget) override;		

	};
}
