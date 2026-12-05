#include "CanvasComponent.h"

#include "Engine.h"
#include "RectTransformComponent.h"
#include "UIElementComponent.h"
#include "BulletCollision/BroadphaseCollision/btBroadphaseProxy.h"
#include "GL/glew.h"
#include "scene/GameObject.h"
#include "graphics/VertexLayout.h"
#include "render/Mesh.h"

namespace eng
{
    void CanvasComponent::Init()
    {
        VertexLayout layout;
        // Position
        layout.elements.push_back({
            VertexElement::PositionIndex,
            2,
            GL_FLOAT,
            0
        });
        // Color
        layout.elements.push_back({
            VertexElement::ColorIndex,
            4,
            GL_FLOAT,
            sizeof(float) * 2,
        });
        // UV
        layout.elements.push_back({
            VertexElement::UVIndex,
            2,
            GL_FLOAT,
            sizeof(float) * 6,
        });
        layout.stride = sizeof(float) * 8;
        
        m_mesh = std::make_shared<Mesh>(layout, m_vertices, m_indices);
    }
    
    void CanvasComponent::LoadProperties(const nlohmann::json& properties)
    {
        bool active = properties.value("active", true);
        SetActive(active);
    }

    void CanvasComponent::Update(float DeltaTime)
    {
        if (!m_active)
        {
            return;
        }
        
        if (auto* rectTransform = GetOwner()->GetComponent<RectTransformComponent>())
        {
            auto& gfx = Engine::GetInstance().GetGraphicsAPI();
            const auto& viewport = gfx.GetViewport();
            rectTransform->SetSize(glm::vec2(
                static_cast<float>(viewport.width), 
                static_cast<float>(viewport.height)
                ));
        }
        
        BeginRendering();
        const auto& children = m_owner->GetChildren();
        for (const auto& child : children)
        {
            if (auto component = child->GetComponent<UIElementComponent>())
            {
                Render(component);
            }
        }
        Flush();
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

    void CanvasComponent::BeginRendering()
    {
        m_vertices.clear();
        m_indices.clear();
        m_batches.clear();
    }

    void CanvasComponent::Flush()
    {
        m_mesh->UpdateDynamic(m_vertices, m_indices);
        auto& gfx = Engine::GetInstance().GetGraphicsAPI();
        const auto& viewport = gfx.GetViewport();
        
        RenderCommandUI command;
        command.mesh = m_mesh.get();
        command.shaderProgram = gfx.GetDefaultUIShaderProgram().get();
        command.batches = m_batches;
        command.screenWidth = viewport.width;
        command.screenHeight = viewport.height;
        
        Engine::GetInstance().GetRenderQueue().Submit(command);
    }

    void CanvasComponent::CollectUI(UIElementComponent* Element, std::vector<UIElementComponent*>& out)
    {
        out.push_back(Element);
        
        const auto& children = Element->GetOwner()->GetChildren();
        for (const auto& child : children)
        {
            if (auto* component = child->GetComponent<UIElementComponent>())
            {
                CollectUI(component, out);
            }
        }
    }

    void CanvasComponent::DrawRect(const glm::vec2& lowerLeftPos, const glm::vec2& upperRightPos,
                                   const glm::vec2& lowerLeftUV, const glm::vec2& upperRightUV, Texture* texture, const glm::vec4& Color)
    {
        uint32_t base = static_cast<uint32_t>(m_vertices.size() / 8);
        
        m_vertices.insert(m_vertices.end(), {
            upperRightPos.x, upperRightPos.y, Color.r, Color.g, Color.b, Color.a, upperRightUV.x, upperRightUV.y,
            lowerLeftPos.x, upperRightPos.y, Color.r, Color.g, Color.b, Color.a, lowerLeftUV.x, upperRightUV.y,
            lowerLeftPos.x, lowerLeftPos.y, Color.r, Color.g, Color.b, Color.a, lowerLeftUV.x, lowerLeftUV.y,
            upperRightPos.x, lowerLeftPos.y, Color.r, Color.g, Color.b, Color.a, upperRightUV.x, lowerLeftUV.y
        });
        
        m_indices.insert(m_indices.end(), { 
            base, base + 1, base + 2, 
            base, base + 2, base + 3
        });
        
        UpdateBatches(texture);
    }

    void CanvasComponent::DrawRect(const glm::vec2& lowerLeftPos, const glm::vec2& upperRightPos,
        const glm::vec4& Color)
    {
        uint32_t base = static_cast<uint32_t>(m_vertices.size() / 8);
        
        m_vertices.insert(m_vertices.end(), {
            upperRightPos.x, upperRightPos.y, Color.r, Color.g, Color.b, Color.a, 1.0f, 1.0f,
            lowerLeftPos.x, upperRightPos.y, Color.r, Color.g, Color.b, Color.a, 0.0f, 1.0f,
            lowerLeftPos.x, lowerLeftPos.y, Color.r, Color.g, Color.b, Color.a, 0.0f, 0.0f,
            upperRightPos.x, lowerLeftPos.y, Color.r, Color.g, Color.b, Color.a, 1.0f, 0.0f
        });
        
        m_indices.insert(m_indices.end(), { 
            base, base + 1, base + 2, 
            base, base + 2, base + 3
        });
        
        UpdateBatches(nullptr);
    }

    void CanvasComponent::SetActive(bool active)
    {
        m_active = active;
    }

    bool CanvasComponent::IsActive() const
    {
        return m_active;
    }

    void CanvasComponent::UpdateBatches(Texture* texture)
    {
        if (m_batches.empty() || m_batches.back().texture != texture)
        {
            m_batches.push_back({texture, 6});
        }
        else
        {
            m_batches.back().indexCount += 6;
        }
    }
}
