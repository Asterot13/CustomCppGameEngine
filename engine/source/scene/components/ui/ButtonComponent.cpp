#include "ButtonComponent.h"

#include "CanvasComponent.h"
#include "RectTransformComponent.h"
#include "scene/GameObject.h"

namespace eng
{
    void ButtonComponent::Render(CanvasComponent* canvas)
    {
        if (!canvas)
        {
            return;
        }
        
        auto rectTransform = GetOwner()->GetComponent<RectTransformComponent>();
        if (!rectTransform)
        {
            return;
        }
        
        auto ownerPosition = rectTransform->GetScreenPosition();
        ownerPosition -= rectTransform->GetSize() * rectTransform->GetPivot();
        
        canvas->DrawRect(ownerPosition, ownerPosition + rectTransform->GetSize(), *m_currentColor);
    }

    bool ButtonComponent::HitTest(const glm::vec2& point)
    {
        auto* rectTransform = GetOwner()->GetComponent<RectTransformComponent>();
        if (!rectTransform)
        {
            return false;
        }
        
        auto ownerPosition = rectTransform->GetScreenPosition();
        auto p1 = ownerPosition - rectTransform->GetSize() * rectTransform->GetPivot();
        auto p2 = p1 + rectTransform->GetSize();
        
        return (p1.x <= point.x && p2.x >= point.x && p1.y <= point.y && p2.y >= point.y); 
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
