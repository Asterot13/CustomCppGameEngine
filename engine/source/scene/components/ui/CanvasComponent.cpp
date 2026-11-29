#include "CanvasComponent.h"
#include "UIElementComponent.h"
#include "scene/GameObject.h"

namespace eng
{
    void CanvasComponent::Update(float DeltaTime)
    {
        const auto& children = m_owner->GetChildren();
        for (const auto& child : children)
        {
            if (auto component = child->GetComponent<UIElementComponent>())
            {
                Render(component);
            }
        }
    }

    void CanvasComponent::Render(UIElementComponent* Element)
    {
        if (!Element)
        {
            return;
        }
        
        Element->Render(this);
        
        const auto& children = Element->GetOwner()->GetChildren();
        for (const auto& child : children)
        {
            if (auto component = child->GetComponent<UIElementComponent>())
            {
                Render(component);
            }
        }
    }
}
