#pragma once

namespace eng
{
    class CanvasComponent;
    
    class UIInputSystem
    {
    public:
        void Update(float deltaTime);
        void SetActive(bool active);
        bool IsActive() const;
        void SetCanvas(CanvasComponent* canvas);
        
    private:
        bool m_active = false;
        CanvasComponent* m_canvas = nullptr;
    };
}
