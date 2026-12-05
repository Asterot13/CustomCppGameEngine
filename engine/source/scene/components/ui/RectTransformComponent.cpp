#include "RectTransformComponent.h"
#include <glm/vec2.hpp>
#include "scene/GameObject.h"

namespace eng
{
    const glm::vec2& RectTransformComponent::GetSize() const
    {
        return m_size;
    }

    void RectTransformComponent::LoadProperties(const nlohmann::json& properties)
    {
        if (properties.contains("size"))
        {
            auto& sizeObj = properties["size"];
            SetSize(glm::vec2(
                sizeObj.value("x", 1.0f),
                sizeObj.value("y", 1.0f)
                ));
        }
        
        if (properties.contains("anchor"))
        {
            auto& anchorObj = properties["anchor"];
            SetAnchor(glm::vec2(
                anchorObj.value("x", 0.0f),
                anchorObj.value("y", 1.0f)
                ));
        }
        
        if (properties.contains("pivot"))
        {
            auto& pivotObj = properties["pivot"];
            SetPivot(glm::vec2(
                pivotObj.value("x", 0.0f),
                pivotObj.value("y", 1.0f)
                ));
        }
    }

    void RectTransformComponent::SetSize(const glm::vec2& size)
    {
        m_size = size;
    }
    
    const glm::vec2& RectTransformComponent::GetAnchor() const
    {
        return m_anchor;
    }
    
    void RectTransformComponent::SetAnchor(const glm::vec2& anchor)
    {
        m_anchor = anchor;
    }
    
    const glm::vec2& RectTransformComponent::GetPivot() const
    {
        return m_pivot;
    }
    
    void RectTransformComponent::SetPivot(const glm::vec2& pivot)
    {
        m_pivot = pivot;
    }
    
    glm::vec2 RectTransformComponent::GetScreenPosition() const
    {
        auto* parent = GetOwner()->GetParent();
        auto* parentRect = parent ? parent->GetComponent<RectTransformComponent>() : nullptr;
        
        if (!parentRect)
        {
            return GetOwner()->GetPosition2D();
        }
        
        return parentRect->GetScreenPosition() + (m_anchor - parentRect->GetPivot()) * parentRect->GetSize() + GetOwner()->GetPosition2D();
    }
}
