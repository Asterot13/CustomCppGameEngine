#pragma once
#include <vector>

namespace eng
{
    class CanvasComponent;
    class UIElementComponent;
    
    class UIInputSystem
    {
    public:
        void Update(float deltaTime);
        void SetActive(bool active);
        bool IsActive() const;
        CanvasComponent* GetCanvas() const;
        void SetCanvas(CanvasComponent* canvas);
        
        std::vector<UIElementComponent*> CollectUI(CanvasComponent* canvas);
        
    private:
        bool m_active = false;
        CanvasComponent* m_canvas = nullptr;
        UIElementComponent* m_hovered = nullptr;
        UIElementComponent* m_pressed = nullptr;
    };
}
