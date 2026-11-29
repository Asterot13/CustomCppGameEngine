#include "Component.h"
#include <iostream>

namespace eng
{
    size_t Component::next_id = 1;

    void Component::Init()
    {
    }

    void Component::Update(float DeltaTime)
    {
        
    }

    void Component::LoadProperties(const nlohmann::json& properties)
    {
        
    }

    GameObject* Component::GetOwner() const
    {
        return m_owner;
    }
    
    ComponentFactory& ComponentFactory::GetInstance()
    {
        static ComponentFactory instance;
        return instance;
    }

    Component* ComponentFactory::CreateComponent(const std::string& name)
    {
        auto it = m_componentCreators.find(name);
        if (it != m_componentCreators.end())
        {
            return it->second->CreateComponent();
        }
        
        std::cerr << "Unknown Component type: '" << name << "'. Check type name and registration.\n";
        return nullptr;
    }

    bool ComponentFactory::HasParent(size_t ObjectType, size_t ParentType)
    {
        auto record = m_parentMap.find(ObjectType);
        if (record == m_parentMap.end())
        {
            return false;
        }
        
        auto& parents = record->second;
        if (std::find(parents.begin(), parents.end(), ParentType) != parents.end())
        {
            return true;
        }
        
        for (auto& p : parents)
        {
            if (HasParent(p, ParentType))
            {
                return true;
            }
        }
        
        return false;
    }
}
