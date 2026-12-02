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
        
        canvas->DrawRect(position, position + m_rect.x, *m_currentColor);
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
}
