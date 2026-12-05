#include "UIInputSystem.h"
#include "CanvasComponent.h"
#include "UIElementComponent.h"
#include "Engine.h"
#include "GLFW/glfw3.h"
#include "scene/GameObject.h"

namespace eng
{
    void UIInputSystem::Update(float deltaTime)
    {
        if (!m_active || !m_canvas || !m_canvas->IsActive())
        {
            return;
        }
        
        auto& inputManager = Engine::GetInstance().GetInputManager();
        bool mousePressed = inputManager.WasMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool mouseReleased = inputManager.WasMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT);
        
        auto mousePosition = inputManager.GetMousePositionCurrent();
        mousePosition.y = Engine::GetInstance().GetGraphicsAPI().GetViewport().height - mousePosition.y;
        
        UIElementComponent* hitComponent = nullptr;
        auto uiElements = CollectUI(m_canvas);
        for (auto& uiElement : uiElements)
        {
            if (uiElement->HitTest(mousePosition))
            {
                hitComponent = uiElement;
                break;
            }
        }
        
        if (m_hovered != hitComponent)
        {
            if (m_hovered)
            {
                m_hovered->OnPointerExit();
            }
            
            m_hovered = hitComponent;
            if (m_hovered)
            {
                m_hovered->OnPointerEnter();
            }
            m_pressed = nullptr;
        }
        
        if (!m_pressed)
        {
            if (mousePressed && m_hovered)
            {
                m_pressed = m_hovered;
                m_pressed->OnPointerDown();
            }
        }
        
        if (mouseReleased)
        {
            if (m_pressed)
            {
                m_pressed->OnPointerUp();
                if (m_hovered == m_pressed)
                {
                    m_pressed->OnClick();
                }
            }
            
            m_pressed = nullptr;
        }
    }

    void UIInputSystem::SetActive(bool active)
    {
        m_active = active;
    }

    bool UIInputSystem::IsActive() const
    {
        return m_active;
    }

    CanvasComponent* UIInputSystem::GetCanvas() const
    {
        return m_canvas;
    }

    void UIInputSystem::SetCanvas(CanvasComponent* canvas)
    {
        m_canvas = canvas;
    }

    std::vector<UIElementComponent*> UIInputSystem::CollectUI(CanvasComponent* canvas)
    {
        std::vector<UIElementComponent*> result;
        GameObject* canvasObject = canvas->GetOwner();
        const auto& children = canvasObject->GetChildren();
        
        for (const auto& child : children)
        {
            if (auto component = child->GetComponent<UIElementComponent>())
            {
                canvas->CollectUI(component, result);
            }
        }
        
        return result;
    }
}
