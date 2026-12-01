#include "TextComponent.h"
#include "font/Font.h"
#include "Engine.h"
#include "scene/GameObject.h"

namespace eng
{
    void TextComponent::Render(CanvasComponent* canvas)
    {
        if (m_text.empty() || !m_font || !canvas)
        {
            return;
        }
        
        
    }

    void TextComponent::LoadProperties(const nlohmann::json& properties)
    {
        const std::string text = properties.value("text", "");
        SetText(text);
        
        if (properties.contains("font"))
        {
            const auto& fontObject = properties["font"];
            std::string path = fontObject.value("path", "");
            int fontSize = fontObject.value("size", 12);
            SetFont(path, fontSize);
        }
        
        if (properties.contains("color"))
        {
            const auto& colorObject = properties["color"];
            glm::vec4 color(
                colorObject.value("r", 1.0),
                colorObject.value("g", 1.0),
                colorObject.value("b", 1.0),
                colorObject.value("a", 1.0)
            );
            SetColor(color);
        }
    }

    const std::string& TextComponent::GetText()
    {
        return m_text;
    }

    void TextComponent::SetText(const std::string& text)
    {
        m_text = text;
    }

    const glm::vec4& TextComponent::GetColor() const
    {
        return m_color;
    }

    void TextComponent::SetColor(const glm::vec4& color)
    {
        m_color = color;
    }

    const std::shared_ptr<Font>& TextComponent::GetFont() const
    {
        return m_font;
    }

    void TextComponent::SetFont(const std::shared_ptr<Font>& font)
    {
        m_font = font;
    }

    void TextComponent::SetFont(const std::string& path, int size)
    {
        m_font = Engine::GetInstance().GetFontManager().GetFont(path, size);
    }

    glm::vec2 TextComponent::GetPivotPos() const
    {
        auto pos = m_owner->GetWorldPosition2D();
        
        glm::vec2 rect(0.0f);
        for (const auto& c : m_text)
        {
            const auto& desc = m_font->GetGlyphDescription(c);
            rect.x += static_cast<float>(desc.advance);
            rect.y = std::max(rect.y, static_cast<float>(desc.height));
        }
        
        pos.x -= std::round(rect.x * m_pivot.x);
        pos.y -= std::round(rect.y * m_pivot.y);
        return pos;
    }
}
