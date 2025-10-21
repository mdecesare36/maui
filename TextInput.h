#pragma once

#include "Widget.h"
#include "Text.h"
#include "Animation.h"

namespace MAUI
{
	class TextInput : public Widget, public MTextInput_
	{
	public:
		TextInput
		(
			const std::wstring& initialContent,
			const Text::Format& format,
			const Colour& colour = D2D1::ColorF::Black,
			int width = 10, // measured in number of characters
			Size padding = { 4.0f, 4.0f }
		);
		// Statically sized
		virtual void updateAvailableSize(const MAUI::Size&) override {} 
		void setContent(const std::wstring& c);

		virtual void mouseEnter() override;
		virtual bool mouseMove(const Coordinate& c);
		virtual void mouseMoveOutside() override;
		virtual void leftMouseDown(const Coordinate& c) override;
		void displayCaretAt(const Coordinate& tc);
		void leftMouseUp(const Coordinate& c);
		Coordinate toTextCoords(const Coordinate& c);
		virtual void leftMouseUpOutside() override;
		virtual void endFocus() override;
		virtual void characterInput(wchar_t c) override;
		virtual void keyDown(WPARAM keyCode) override;

	private:
		virtual void forEachChild(const std::function<void(Widget*)>& f) override;
		virtual void privDraw(const RenderTarget& renderTarget) override;
		void drawCaret(const MAUI::RenderTarget& renderTarget);
		float getCaretPosition();
		void setSize(int width);
		void updateDisplayedText();
		void updateTextOffset();
		void deleteTextSelection();
		UINT32 skipCaretRight();
		UINT32 skipCaretLeft();
		bool isStoppingCharacter(wchar_t c);
		UINT32 caretPosFromMovement(WPARAM keyCode);
		void updateCaretOffset();

		bool withinText = false;
		bool pressed = false;
		D2D1_RECT_F selArea = { 0.0f, 0.0f, 0.0f, 0.0f }; // relative to text widget
		Coordinate coords{ 0.0f, 0.0f };
		UINT32 caretPos = 0; // The character which the caret should be placed *before*
		Size padding;
		std::wstring content = L"";
		float availableTextWidth = 0.0f;
		float textOffset = 0.0f;
		Text text;
		RoundedSolidFillRectangle rect;
		float caretOffset = -1.0f;
		NumericAnimator caretAnimator{&caretOffset};

		static constexpr auto bgColour = D2D1::ColorF::White;
		static constexpr auto outlineColour = D2D1::ColorF::Black;
		static constexpr auto radPerc = 0.3f;
		static constexpr float outlineStrokeWidth = 2.0f;
	};
}
