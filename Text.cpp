#include "Text.h"
#include "Mouse.h"
#include "App.h"
#include "assert.h"

namespace MAUI
{
    DWriteFactory::DWriteFactory()
    {
        HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&pFactory));

        COMTHROW;
    }

    IDWriteFactory* DWriteFactory::get()
    {    
        static DWriteFactory fac{};
        // for debugging
        assert(fac.pFactory);
        return fac.pFactory;
    }

    Text::Layout::Layout(const std::wstring content, const Format& format, float maxWidth, float maxHeight)
        : content{ content }, format{ format }, maxWidth{ maxWidth }, maxHeight{ maxHeight }
    {
        createTextFormat(format);

        // create text layout

        createTextLayout(content);
    }

    void Text::Layout::createTextLayout(const std::wstring& content)
    {
        HRESULT hr = DWriteFactory::get()->CreateTextLayout(
            content.data(),
            static_cast<UINT32>(content.size()),
            pTextFormat.get(),
            maxWidth,
            maxHeight,
            &pTextLayout
        );

        COMTHROW;
    }

    void Text::Layout::createTextFormat(const MAUI::Text::Format& format)
    {
        HRESULT hr = DWriteFactory::get()->CreateTextFormat(
            format.font.c_str(),
            NULL,
            format.weight,
            format.style,
            format.stretch,
            format.size,
            L"", //locale
            &pTextFormat
        );

        COMTHROW;
    }

    DWRITE_TEXT_METRICS Text::Layout::getMetrics() const
    {
        DWRITE_TEXT_METRICS textMetrics;

        HRESULT hr = pTextLayout->GetMetrics(&textMetrics);

        COMTHROW;

        return textMetrics;
    }

    void Text::Layout::setContent(const std::wstring& content)
    {
        createTextLayout(content);
    }

    void Text::privDraw(const RenderTarget& renderTarget)
    {
        if (selectable && hasSel)
        {
            highlight.rect.draw(renderTarget);
        }
        
        renderTarget->DrawTextLayout(
            { 0.0f, 0.0f },
            layout.getLayout(),
            brush.get()
        );        
    }

    void Text::privCreateDeviceDependentResources(const RenderTarget& renderTarget)
    {
        
    }

    Text::Text(const std::wstring content, const Format& format, Colour colour, float maxWidth, float maxHeight)
        : brush{ colour }, layout {
        content, format, maxWidth, maxHeight
    }
    {
        // Set the right size
        setSize(layout.getSize());
        addChildResource(&highlight.rect);
        addChildResource(&brush);
    }

    void Text::Layout::setFontSize(float sz)
    {
        HRESULT hr = E_FAIL;
        hr = pTextLayout->SetFontSize(sz, {0, static_cast<UINT32>(content.size())});
        COMTHROW;
    }

    Size Text::Layout::getSize()
    {
        const auto mt = getMetrics();
        return { mt.width, mt.height };
    }

    Size Text::Layout::getSize(UINT32 noChars)
    {
        // Get metrics don't work with spaces, so we can do this instead
        // Unfortunately we don't know how much text we have...
        const auto mt = getMetrics();
        return { xFromPos(noChars - 1), mt.height };
    }

    // Get the text position corresponding to the coordinate c
    UINT32 Text::Layout::textPosHitTest(const Coordinate& c)
    {
        BOOL isTrailingHit;
        return textPosHitTest(c, &isTrailingHit);
    }

    UINT32 Text::Layout::textPosHitTest(const Coordinate& c, BOOL* isTrailingHit)
    {
        HRESULT hr = E_FAIL;
        DWRITE_HIT_TEST_METRICS met;
        BOOL isInside;
        hr = pTextLayout->HitTestPoint(
            c.dipX, c.dipY, isTrailingHit, &isInside, &met
        );
        COMTHROW;
        return met.textPosition;
    }

    // x pos of right side of character
    float Text::Layout::xFromPos(const UINT32& p)
    {
        FLOAT x, y;
        DWRITE_HIT_TEST_METRICS met;
        HRESULT hr = pTextLayout->HitTestTextPosition(
            p, true, &x, &y, &met
        );
        return x;
    }

    std::vector<D2D1_RECT_F> Text::Layout::getRectsFromTextRange(const UINT32& start, const UINT32& length)
    {
        HRESULT hr = E_FAIL;
        DWRITE_HIT_TEST_METRICS met;
        UINT32 numberOfGeometries;
        hr = pTextLayout->HitTestTextRange(
            start, length,
            0.0f, 0.0f, &met,
            1, &numberOfGeometries
        );
        COMTHROW;
        return std::vector<D2D1_RECT_F>{ {met.left, met.top, met.left + met.width, met.top + met.height} };
    }

    D2D1_RECT_F Text::Layout::getCharacterRect(const UINT32& pos)
    {
        FLOAT x, y;
        DWRITE_HIT_TEST_METRICS met;
        HRESULT hr = pTextLayout->HitTestTextPosition(
            pos, false, &x, &y, &met
        );
        COMTHROW;
        return { met.left, met.top, met.left + met.width, met.top + met.height };
    }

    void Text::setFontSize(float newSize)
    {
        layout.setFontSize(newSize);
    }

    void Text::setColour(const Colour& c)
    {
        brush.setColour(c);
    }

    void Text::setText(const std::wstring& text)
    {
        layout.setContent(text);
        setSize(layout.getSize(static_cast<UINT32>(text.size())));
    }

    void Text::setText(PCTSTR text)
    {
        setText(std::wstring{ text });
    }

    bool Text::mouseMove(const Coordinate& c)
    {
        getApp()->mouse.setCurrentWidget(this, c);
        return true;
    }

    void Text::mouseEnter()
    {
        if (selectable)
        {
            getApp()->mouse.setCursor(Mouse::Type::TextSelect);
        }
    }

    void Text::mouseLeave()
    {
        if (selectable)
            getApp()->mouse.setPreviousCursor();
    }

    void Text::endFocus()
    {
        hasSel = false;
    }

    void Text::setSelectionArea(const D2D1_RECT_F& area)
    {
        // Calculate the rectangle to highlight
        // area should be relative to the layout box (i.e. this text's relative coords)

        BOOL trailing = false;
        auto tp1 = layout.textPosHitTest({ area.left, area.top }, &trailing);
        if (trailing) tp1++;
        auto tp2 = layout.textPosHitTest({ area.right, area.bottom }, &trailing);
        if (trailing) tp2++;
        if (tp1 > tp2)
        {
            std::swap(tp1, tp2); // so now tp1 < tp2
        }
           
        setSelection(tp1, tp2 - tp1);
    }

    void Text::setSelection(UINT32 start, UINT32 length)
    {
        hasSel = length != 0;
        highlight.startPos = start;
        highlight.length = length;
        highlight.rect.setRect(layout.getRectsFromTextRange(start, length).front());
    }

    UINT32 Text::getCaretPositioning(const Coordinate& c)
    {
        BOOL isTrailing = false;
        UINT32 cnt = layout.textPosHitTest(c, &isTrailing);
        if (isTrailing) cnt++;
        return cnt;
    }

    float Text::getXFromCharacterPos(const UINT32& pos)
    {
        return layout.xFromPos(pos);
    }

    void Text::getSelection(UINT32* start, UINT32* length)
    {
        *start = highlight.startPos;
        *length = highlight.length;
    }

    bool Text::hasSelection()
    {
        return hasSel;
    }

}
