#include "TextInput.h"
#include "Graphics.h"
#include "App.h"
#include <cwctype>

namespace MAUI
{
    TextInput::TextInput
    (
        const std::wstring& initialContent,
        const Text::Format& format,
        const Colour& colour,
        int width, // measured in number of characters
        Size padding
	) : text{ L"", format, colour }, padding{ padding },
        rect{ bgColour }, content{initialContent}
    {
        addChildResource(&rect);
        setSize(width);
        updateDisplayedText();
        text.setSelectable(true);
        const Rectangle::OutlineFormat f = { D2D1::ColorF::Black, outlineStrokeWidth };
        rect.setOutline(f);
    }

	void TextInput::setContent(const std::wstring& c)
    {
        content = c;
    }

    void TextInput::mouseEnter()
    {
        getApp()->mouse.setCursor(Mouse::Type::TextSelect);
    }

    bool TextInput::mouseMove(const Coordinate& c)
    {
        const auto size = getSize();
        D2D1_RECT_F rectWithoutPadding;
        rectWithoutPadding.left = padding.width;
        rectWithoutPadding.right = size.width - padding.width;
        rectWithoutPadding.top = padding.height;
        rectWithoutPadding.bottom = size.height - padding.height;
        if (Rectangle::rectContains(rectWithoutPadding, c))
        {
            getApp()->mouse.setCurrentWidget(this, c);
            return true;
        }
        return false;
    }

    void TextInput::mouseMoveOutside()
    {
        // Mouse move logic:        
        if (pressed)
        {
            const auto c = getApp()->mouse.getGlobalCoords() - coords;
            const auto point = toTextCoords(c);
            selArea.bottom = point.dipY;
            selArea.right = point.dipX;
            text.setSelectionArea(selArea);
            displayCaretAt(c);
        }
    }

    void TextInput::leftMouseDown(const Coordinate& c)
    {
        pressed = true;

        displayCaretAt(c);

        const auto tc = toTextCoords(c);
        selArea.top = tc.dipY;
        selArea.left = tc.dipX;
        text.clearSelection();
        const auto gc = getApp()->mouse.getGlobalCoords();
        coords = gc - c;
        getApp()->mouse.getMouseMoveMessages(this);
    }

    void TextInput::displayCaretAt(const Coordinate& c)
    {
        const auto tc = toTextCoords(c);
        const auto caret = getApp()->getCaret();
        caretPos = text.getCaretPositioning(tc);
        updateDisplayedText();
        caret->show();
    }

    void TextInput::leftMouseUp(const Coordinate& c)
    {
    }

    Coordinate TextInput::toTextCoords(const Coordinate& c)
    {
        return { c.dipX - padding.width - textOffset, c.dipY - padding.height };
    }

    void TextInput::leftMouseUpOutside()
    {
        pressed = false;
        getApp()->mouse.stopGettingMouseMoveMessages(this);
    }

    void TextInput::endFocus()
    {
        Widget::endFocus();
        text.endFocus();
        textOffset = 0.0f;
        getApp()->getCaret()->hide();
    }

    void TextInput::characterInput(wchar_t c)
    {
        if (iswprint(c))
        {
            if (text.hasSelection())
            {
                UINT32 start, length;
                text.getSelection(&start, &length);
                content.replace(start, length, 1, c);
                caretOffset = 0.0f;
                caretPos = start + 1;
                text.clearSelection();
            }
            else
            {
                content.insert(caretPos++, 1, c);
            }
            updateDisplayedText();
        }
    }

    void TextInput::keyDown(WPARAM keyCode)
    {
        static constexpr auto VK_A_KEY = 0x41;
        auto& keyboard = getApp()->keyboard;

        switch (keyCode)
        {
        case VK_BACK:
        {
            if (text.hasSelection())
                deleteTextSelection();
            else
            {
                if (keyboard.keyIsPressed(VK_CONTROL))
                {
                    const auto leftPos = skipCaretLeft();
                    content.erase(leftPos, caretPos - leftPos);
                    caretPos = leftPos;
                }
                else if (caretPos > 0)
                {
                    content.erase(--caretPos, 1);
                }
            }
            break;
        }

        case VK_DELETE:
        {
            if (text.hasSelection())
                deleteTextSelection();
            else
            {
                if (keyboard.keyIsPressed(VK_CONTROL))
                {
                    const auto rightPos = skipCaretRight();
                    content.erase(caretPos, rightPos - caretPos);
                }
                else if (caretPos < content.size()) content.erase(caretPos, 1);
            }
            break;
        }

        case VK_LEFT:
        case VK_RIGHT:
        case VK_HOME:
        case VK_END:
        {
            // Movement keys
            auto newPos = caretPosFromMovement(keyCode);
            if (keyboard.keyIsPressed(VK_SHIFT))
            {
                // extend selection
                UINT32 start, length, end;
                if (text.hasSelection())
                {
                    text.getSelection(&start, &length);
                    end = start + length;
                    if (caretPos == start)
                    {
                        start = newPos;
                    }
                    else if (caretPos == end)
                    {
                        end = newPos;
                    }
                    if (start > end) std::swap(start, end);
                }
                else
                {
                    start = caretPos;
                    end = newPos;
                    if (start > end) std::swap(start, end);

                }
                length = end - start;
                text.setSelection(start, length);
            }
            else
            {
                text.clearSelection();                
            }
            caretPos = newPos;
            break;
        }

        case VK_A_KEY:
            if (getApp()->keyboard.keyIsPressed(VK_CONTROL))
            {
                text.setSelection(0, static_cast<UINT32>(content.size()));
                caretPos = static_cast<UINT32>(content.size());
            }
            break;
        }
        updateDisplayedText();
    }

    void TextInput::setSize(int w)
    {
        const Text::Layout testLayout = Text::Layout{
            std::wstring(w, L'X'), text.getFormat(),
                10000.0f, 0.0f};
        const auto metrics = testLayout.getMetrics();
        availableTextWidth = metrics.width;
        const auto width = metrics.width + (2.0f * padding.width);
        const auto height = metrics.height + (2.0f + padding.height);
        const Size size = { width, height };
        Widget::setSize(size);
        rect.setRect(Rectangle::rectFromSize(size));
        rect.setRadPerc(radPerc);
    }

    void TextInput::updateDisplayedText()
    {
        text.setText(content);
        // Update text offset
        // If the caret would appear too far right or left, offset the text accordingly
        if (getApp()) updateCaretOffset();
    }

    void TextInput::updateTextOffset()
    {
        const auto cp = getCaretPosition();
        if (text.getSize().width < availableTextWidth || cp < availableTextWidth)
            textOffset = 0.0f;
        else
            textOffset = availableTextWidth - cp;
    }

    void TextInput::deleteTextSelection()
    {
        UINT32 start, length;
        if (text.hasSelection())
        {
            text.getSelection(&start, &length);
            text.clearSelection();
            content.erase(start, length);
            caretPos = start;
            updateDisplayedText();
        }
    }

    // Gets caret position of the end of the word, called
    // after pressing <C-Right>
    UINT32 TextInput::skipCaretRight()
    {
        // Moves to the right until we reach a stopping character
        // If there is whitespace, skip to the end of the whitespace
        // do while bc we want to move at least once

        if (caretPos == content.size()) return caretPos; // can't move

        UINT32 i = caretPos;
        const auto size = content.size();

        if (i == size) return i;

        ++i;

        for (; i < size && !isStoppingCharacter(content[i]); ++i);

        // Skip whitespace

        for (; i < size && std::iswspace(content[i]); ++i);

        return i;
    }

    // Gets caret position of the beginning of the word, called
    // after pressing <C-Left>
    UINT32 TextInput::skipCaretLeft()
    {
        // If there is whitespace, skip to the end of the whitespace
        // Moves to the left until we reach a stopping character
        // do while bc we want to move at least once

        // At any time we are examining the character at `i - 1`

        // Here are some words

        UINT32 i = caretPos;
        
        // Skip whitespace

        for (; i > 0 && std::iswspace(content[i - 1]); --i);

        // Skip all the stopping characters

        if (i == 0) return 0;

        --i;

        if (isStoppingCharacter(content[i])) return i;

        for (; i > 0 && !isStoppingCharacter(content[i - 1]); --i);

        return i;
    }

    bool TextInput::isStoppingCharacter(wchar_t c)
    {
        static const std::wstring stoppingChars{ L"().,?!\"£$%^&*[]{}+=-_\\/" };
        return stoppingChars.find(c) != -1 || iswspace(c);
    }

    UINT32 TextInput::caretPosFromMovement(WPARAM keyCode)
    {
        UINT32 ret = caretPos;
        auto& keyboard = getApp()->keyboard;
        switch (keyCode)
        {
        case VK_LEFT:
            if (keyboard.keyIsPressed(VK_CONTROL))
            {
                ret = skipCaretLeft();
            }
            else
            {
                if (ret > 0) ret--;
            }
            break;

        case VK_RIGHT:
            if (keyboard.keyIsPressed(VK_CONTROL))
            {
                ret = skipCaretRight();
            }
            else
            {
                if (ret < content.size()) ret++;
            }
            break;

        case VK_HOME:
            // to beginning
            ret = 0;
            break;

        case VK_END:
            ret = static_cast<UINT32>(content.size());
            break;
        }
        return ret;
    }

    void TextInput::updateCaretOffset()
    {
        static UINT32 prev = 0;

        getApp()->getCaret()->pauseAnimation();
        
        float newOffset;

        if (caretPos == 0)
            newOffset = 0.0f;
        else
            newOffset = text.getXFromCharacterPos(caretPos - 1);

        if (caretOffset < 0.0f)
            caretOffset = newOffset;
        else if (caretPos != prev)
        {
            prev = caretPos;
            caretAnimator.stopAnimation();
            caretAnimator.beginAnimation(50.0f, Animator::FunctionType::EaseInOutCubic, newOffset);
        }

        getApp()->getCaret()->continueAnimation();
    }

    void TextInput::forEachChild(const std::function<void(Widget*)>& f)
    {
        f(&text);
    }

    void TextInput::privDraw(const RenderTarget& renderTarget)
    {
        updateTextOffset();

        rect.draw(renderTarget);
        const auto prev = renderTarget.addTranslation(padding.width, padding.height);

        // Clip text
        renderTarget.addClip({ 0.0f, 0.0f, availableTextWidth, getSize().height });
        // Align to the right if we are editing
        renderTarget.addTranslation(textOffset, 0.0f);
        text.draw(renderTarget);
        renderTarget.removeClip();

        drawCaret(renderTarget);

        renderTarget.setTransformation(prev);
    }

    void TextInput::drawCaret(const MAUI::RenderTarget& renderTarget)
    {
        auto caret = getApp()->getCaret();
        caret->setHeight(text.getSize().height);
        renderTarget.addTranslation(getCaretPosition(), 0.0f);
        caret->draw(renderTarget);
    }

    float TextInput::getCaretPosition()
    {
        return caretOffset;
    }

}