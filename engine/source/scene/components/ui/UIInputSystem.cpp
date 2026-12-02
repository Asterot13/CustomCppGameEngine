#include "UIInputSystem.h"
#include "CanvasComponent.h"
#include "Engine.h"
#include "GLFW/glfw3.h"

namespace eng
{
    void UIInputSystem::Update(float deltaTime)
    {
        if (!m_active || !m_canvas)
        {
            return;
        }
        
        auto& inputManager = Engine::GetInstance().GetInputManager();
        bool mouseDown = inputManager.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool mousePressed = inputManager.WasMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool mouseReleased = inputManager.WasMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT);
        
        auto mousePosition = inputManager.GetMousePositionCurrent();
        mousePosition.y = Engine::GetInstance().GetGraphicsAPI().GetViewport().height - mousePosition.y;
    }

    void UIInputSystem::SetActive(bool active)
    {
        m_active = active;
    }

    bool UIInputSystem::IsActive() const
    {
        return m_active;
    }

    void UIInputSystem::SetCanvas(CanvasComponent* canvas)
    {
        m_canvas = canvas;
    }
}
