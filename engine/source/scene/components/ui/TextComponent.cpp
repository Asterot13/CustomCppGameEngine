#include "TextComponent.h"

namespace eng
{
    void TextComponent::Render(CanvasComponent* canvas)
    {
        UIElementComponent::Render(canvas);
    }

    const std::string& TextComponent::GetText()
    {
        return m_text;
    }

    void TextComponent::SetText(const std::string& text)
    {
        m_text = text;
    }
}
