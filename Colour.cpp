#include "Colour.h"
#include <assert.h>

Colour Colour::inverse() const
{
    Colour ret = *this;
    ret.colour.r = 1.0f - ret.colour.r;
    ret.colour.g = 1.0f - ret.colour.g;
    ret.colour.b = 1.0f - ret.colour.b;
    return ret;
}

Colour Colour::darken() const
{
    constexpr float delta = 0.05f;
    Colour ret = *this;
    ret.colour.r = (ret.colour.r - delta < 0.0f) ? ret.colour.r + delta : ret.colour.r - delta;
    ret.colour.g = (ret.colour.g - delta < 0.0f) ? ret.colour.g + delta : ret.colour.g - delta;
    ret.colour.b = (ret.colour.b - delta < 0.0f) ? ret.colour.b + delta : ret.colour.b - delta;
    return ret;
}

Colour Colour::lighten() const
{
    constexpr float delta = 0.05f;
    Colour ret = *this;
    ret.colour.r = (ret.colour.r + delta > 1.0f) ? ret.colour.r - delta : ret.colour.r + delta;
    ret.colour.g = (ret.colour.g + delta > 1.0f) ? ret.colour.g - delta : ret.colour.g + delta;
    ret.colour.b = (ret.colour.b + delta > 1.0f) ? ret.colour.b - delta : ret.colour.b + delta;
    return ret;
}

void Colour::setRainbow(float pc)
{
    assert(pc >= 0.0f && pc <= 1.0f);
    float t = pc * 3.0f;
    colour.r = max(0.0f, min(1.0f, t));
    t -= 1.0f;
    colour.g = max(0.0f, min(1.0f, t));
    t -= 1.0f;
    colour.b = max(0.0f, t);
}

void Colour::setAlpha(const float& a)
{
    colour.a = a;
}

void Colour::operator+=(const Colour& other)
{
    colour.r = min(1.0f, colour.r + other.colour.r);
    colour.g = min(1.0f, colour.g + other.colour.g);
    colour.b = min(1.0f, colour.b + other.colour.b);
}

void Colour::operator*=(const float& other)
{
    assert(other > 0.0f);
    colour.r = min(1.0f, colour.r * other);
    colour.g = min(1.0f, colour.g * other);
    colour.b = min(1.0f, colour.b * other);
}

Colour Colour::operator*(const float& second)
{
    Colour copy = *this;
    copy *= second;
    return copy;
}

Colour Colour::operator+(const float& second)
{
    Colour copy = *this;
    copy += second;
    return copy;
}

void Colour::operator-=(const Colour& other)
{
    colour.r = min(1.0f, colour.r - other.colour.r);
    colour.g = min(1.0f, colour.g - other.colour.g);
    colour.b = min(1.0f, colour.b - other.colour.b);
}

void Colour::operator+=(const float& other)
{
    colour.r = min(1.0f, colour.r + other);
    colour.g = min(1.0f, colour.g + other);
    colour.b = min(1.0f, colour.b + other);
}