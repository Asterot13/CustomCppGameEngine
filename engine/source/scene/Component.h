#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>

namespace eng
{
    class GameObject;
    class Component
    {
    public:
        virtual ~Component() = default;
        virtual void Init();
        virtual void Update(float DeltaTime);
        virtual void LoadProperties(const nlohmann::json& properties);
        virtual size_t GetTypeID() const = 0;
        
        GameObject* GetOwner() const;
        
        template<typename T>
        static size_t StaticTypeID()
        {
            static size_t typeID = next_id++;
            return typeID;
        }
        
    protected:
        GameObject* m_owner = nullptr;
        
        friend class GameObject;
        
    private:
        static size_t next_id;
    };
    
    class ComponentCreatorBase
    {
    public:
        virtual ~ComponentCreatorBase() = default;
        virtual Component* CreateComponent() = 0;
    };
    
    template<typename T>
    class ComponentCreator : public ComponentCreatorBase
    {
    public:
        Component* CreateComponent() override
        {
            return new T();
        }
    };
    
    // Factory for creating components
    class ComponentFactory
    {
    public:
        static ComponentFactory& GetInstance();
        
        template<typename T>
        void RegisterComponent(const std::string& name)
        {
            m_componentCreators.emplace(name, std::make_unique<ComponentCreator<T>>());
            m_parentMap[T::TypeID()].push_back(Component::StaticTypeID<Component>());
        }
        
        template<typename T, typename ParentType>
        void RegisterComponent(const std::string& name)
        {
            m_componentCreators.emplace(name, std::make_unique<ComponentCreator<T>>());
            m_parentMap[T::TypeID()].push_back(Component::StaticTypeID<ParentType>());
        }
        
        Component* CreateComponent(const std::string& name);
        bool HasParent(size_t ObjectType, size_t ParentType);
        
    private:
        std::unordered_map<std::string, std::unique_ptr<ComponentCreatorBase>> m_componentCreators;
        std::unordered_map<size_t, std::vector<size_t>> m_parentMap;
    };
    
#define COMPONENT(ComponentClass) \
public: \
    static size_t TypeID() { return eng::Component::StaticTypeID<ComponentClass>(); } \
    size_t GetTypeID() const override { return TypeID(); } \
    static void Register() { eng::ComponentFactory::GetInstance().RegisterComponent<ComponentClass>(std::string(#ComponentClass)); }
    
#define COMPONENT_PARENT(ComponentClass, ParentComponentClass) \
public: \
    static size_t TypeID() { return eng::Component::StaticTypeID<ComponentClass>(); } \
    size_t GetTypeID() const override { return TypeID(); } \
    static void Register() { eng::ComponentFactory::GetInstance().RegisterComponent<ComponentClass, ParentComponentClass>(std::string(#ComponentClass)); }
    
}
