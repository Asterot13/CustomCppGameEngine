#pragma once
#include "UIElementComponent.h"

namespace eng
{
    class TextComponent : public UIElementComponent
    {
        COMPONENT_PARENT(TextComponent, UIElementComponent)
    public:
        void Render(CanvasComponent* canvas) override;
        
        const std::string& GetText();
        void SetText(const std::string& text);
        
    private:
        std::string m_text;
    };
}
