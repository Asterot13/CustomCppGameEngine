#pragma once
#include <glm/vec4.hpp>
#include <glm/vec2.hpp>

#include "UIElementComponent.h"

namespace eng
{
    class Font;
    
    class TextComponent : public UIElementComponent
    {
        COMPONENT_PARENT(TextComponent, UIElementComponent)
    public:
        void Render(CanvasComponent* canvas) override;
        void LoadProperties(const nlohmann::json& properties) override;
        
        const std::string& GetText();
        void SetText(const std::string& text);
        
        const glm::vec4& GetColor() const;
        void SetColor(const glm::vec4& color);
        
        const std::shared_ptr<Font>& GetFont() const;
        void SetFont(const std::shared_ptr<Font>& font);
        void SetFont(const std::string& path, int size);
        
        glm::vec2 GetPivotPos() const;
        
    private:
        std::string m_text;
        glm::vec4 m_color = glm::vec4(1.0f);
        std::shared_ptr<Font> m_font;
    };
}
