#include "TextComponent.h"
#include "font/Font.h"
#include "Engine.h"
#include "scene/GameObject.h"
#include "CanvasComponent.h"
#include "RectTransformComponent.h"

namespace eng
{
    void TextComponent::Render(CanvasComponent* canvas)
    {
        if (m_text.empty() || !m_font || !canvas)
        {
            return;
        }
        
        int width = m_font->GetTexture()->GetWidth();
        int height = m_font->GetTexture()->GetHeight();
        
        auto pos = GetPivotPos();
        float xOrigin =  pos.x;
        float yOrigin =  pos.y;
        
        for (const auto& c : m_text)
        {
            const auto& desc = m_font->GetGlyphDescription(c);
            
            float x1 = xOrigin;
            float y1 = yOrigin - desc.height + desc.yOffset;
            float x2 = x1 + desc.width;
            float y2 = y1 + desc.height;
            
            float u1 = static_cast<float>(desc.x0) / static_cast<float>(width);
            float v1 = static_cast<float>(desc.y0) / static_cast<float>(height);
            float u2 = static_cast<float>(desc.x1) / static_cast<float>(width);
            float v2 = static_cast<float>(desc.y1) / static_cast<float>(height);
            
            xOrigin += desc.advance;
            
            canvas->DrawRect(glm::vec2(x1, y1), 
                glm::vec2(x2, y2), 
                glm::vec2(u1, v2), 
                glm::vec2(u2, v1), 
                m_font->GetTexture().get(), 
                m_color);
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

    glm::vec2 TextComponent::GetPivotPos()
    {
        auto* rectTransform = GetOwner()->GetComponent<RectTransformComponent>();
        auto pos = rectTransform ? rectTransform->GetScreenPosition() : GetOwner()->GetWorldPosition2D();
        
        glm::vec2 rect(0.0f);
        for (const auto& c : m_text)
        {
            const auto& desc = m_font->GetGlyphDescription(c);
            rect.x += static_cast<float>(desc.advance);
            rect.y = std::max(rect.y, static_cast<float>(desc.height));
        }
        
        if (rectTransform)
        {
            pos -= rect * rectTransform->GetPivot();
        }
        
        pos.x = std::round(pos.x);
        pos.y = std::round(pos.y);
        return pos;
    }
}
