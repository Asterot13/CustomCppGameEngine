#pragma once

#include "UIElementComponent.h"
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <functional>

namespace eng
{
    class ButtonComponent : public UIElementComponent
    {
        COMPONENT_PARENT(ButtonComponent, UIElementComponent);
        
    public:
        // UI element functions
        void Render(CanvasComponent* canvas) override;
        bool HitTest(const glm::vec2& point) const override;
        void OnPointerEnter() override;
        void OnPointerExit() override;
        void OnPointerUp() override;
        void OnPointerDown() override;
        void OnClick() override;
        
        void LoadProperties(const nlohmann::json& properties) override;
        
        // Button functions
        void SetRect(const glm::vec2& rect);
        const glm::vec2& GetRect() const;
        void SetColor(const glm::vec4& color);
        const glm::vec4& GetColor() const;
        void SetHoverColor(const glm::vec4& color);
        const glm::vec4& GetHoverColor() const;
        void SetPressedColor(const glm::vec4& color);
        const glm::vec4& GetPressedColor() const;
        
        // Callbacks
        std::function<void()> onClick;
        
    private:
        glm::vec2 m_rect;
        glm::vec4 m_color = glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
        glm::vec4 m_hoveredColor = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
        glm::vec4 m_pressedColor = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
        glm::vec4* m_currentColor = &m_color; 
    };
}
