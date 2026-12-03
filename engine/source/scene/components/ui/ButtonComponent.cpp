#include "ButtonComponent.h"

#include "CanvasComponent.h"
#include "scene/GameObject.h"

namespace eng
{
    void ButtonComponent::Render(CanvasComponent* canvas)
    {
        if (!canvas)
        {
            return;
        }
        
        auto position = GetOwner()->GetWorldPosition2D();
        position.x -= m_rect.x * m_pivot.x;
        position.y -= m_rect.y * m_pivot.y;
        
        canvas->DrawRect(position, position + m_rect, *m_currentColor);
    }

    bool ButtonComponent::HitTest(const glm::vec2& point) const
    {
        auto ownerPosition = GetOwner()->GetWorldPosition2D();
        float x1 = ownerPosition.x - m_rect.x * m_pivot.x;
        float y1 = ownerPosition.y - m_rect.y * m_pivot.y;
        float x2 = x1 + m_rect.x;
        float y2 = y1 + m_rect.y;
        
        return (x1 <= point.x && x2 >= point.x && y1 <= point.y && y2 >= point.y); 
    }

    void ButtonComponent::OnPointerEnter()
    {
        m_currentColor = &m_hoveredColor;
    }

    void ButtonComponent::OnPointerExit()
    {
        m_currentColor = &m_color;
    }

    void ButtonComponent::OnPointerUp()
    {
        m_currentColor = &m_hoveredColor;
    }

    void ButtonComponent::OnPointerDown()
    {
        m_currentColor = &m_pressedColor;
    }

    void ButtonComponent::OnClick()
    {
        if (onClick)
        {
            onClick();
        }
    }

    void ButtonComponent::LoadProperties(const nlohmann::json& properties)
    {
        if (properties.contains("rect"))
        {
            auto rectObj = properties["rect"];
            SetRect(glm::vec2(rectObj.value("x", 1.0f), rectObj.value("y", 1.0f)));
        }
        
        if (properties.contains("color"))
        {
            auto colorObj = properties["color"];
            SetColor(glm::vec4(
                colorObj.value("r", 1.0f),
                colorObj.value("g", 1.0f),
                colorObj.value("b", 1.0f),
                colorObj.value("a", 1.0f)
                ));
        }
        
        if (properties.contains("hovered"))
        {
            auto hoveredObj = properties["hovered"];
            SetHoverColor(glm::vec4(
                hoveredObj.value("r", 1.0f),
                hoveredObj.value("g", 1.0f),
                hoveredObj.value("b", 1.0f),
                hoveredObj.value("a", 1.0f)
            ));
        }
        
        if (properties.contains("pressed"))
        {
            auto pressedObj = properties["pressed"];
            SetPressedColor(glm::vec4(
                pressedObj.value("r", 1.0f),
                pressedObj.value("g", 1.0f),
                pressedObj.value("b", 1.0f),
                pressedObj.value("a", 1.0f)
                ));
        }
    }

    void ButtonComponent::SetRect(const glm::vec2& rect)
    {
        m_rect = rect;
    }

    const glm::vec2& ButtonComponent::GetRect() const
    {
        return m_rect;
    }

    void ButtonComponent::SetColor(const glm::vec4& color)
    {
        m_color = color;
    }

    const glm::vec4& ButtonComponent::GetColor() const
    {
        return m_color;
    }

    void ButtonComponent::SetHoverColor(const glm::vec4& color)
    {
        m_hoveredColor = color;
    }

    const glm::vec4& ButtonComponent::GetHoverColor() const
    {
        return m_hoveredColor;
    }

    void ButtonComponent::SetPressedColor(const glm::vec4& color)
    {
        m_pressedColor = color;
    }

    const glm::vec4& ButtonComponent::GetPressedColor() const
    {
        return m_pressedColor;
    }
}
