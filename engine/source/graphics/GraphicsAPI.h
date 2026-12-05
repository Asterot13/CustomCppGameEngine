#pragma once
#include "GL/glew.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace eng
{
    class ShaderProgram;
    class Material;
    class Mesh;
    
    struct Rect
    {
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
    };
    
    struct ShaderKey
    {
        std::string vertexSource;
        std::string fragmentSource;
        
        bool operator==(const ShaderKey& other) const
        {
            return vertexSource == other.vertexSource && fragmentSource == other.fragmentSource;
        }
    };
    
    struct ShaderKeyHash
    {
        std::size_t operator()(const ShaderKey& key) const
        {
            std::size_t h1 = std::hash<std::string>{}(key.vertexSource);
            std::size_t h2 = std::hash<std::string>{}(key.fragmentSource);
            return h1 ^ (h2 << 1);
        }
    };
    
    enum class BlendMode
    {
        Disabled,
        Alpha,
        Additive,
        Multiply
    };
    
    class GraphicsAPI
    {
    public:
        bool Init();
        std::shared_ptr<ShaderProgram> CreateShaderProgram(const std::string& vertexShaderSource, const std::string& fragmentShaderSource);
        
        void BindShaderProgram(ShaderProgram* shaderProgram);
        void BindMaterial(Material* material);
        void BindMesh(Mesh* mesh);
        void UnbindMesh(Mesh* mesh);
        void DrawMesh(Mesh* mesh);
        
        void SetClearColor(float r, float g, float b, float a);
        void ClearBuffers();
        const Rect& GetViewport();
        void SetViewport(int x, int y, int width, int height);
        void SetDepthTestEnabled(bool enable);
        void SetBlendMode(BlendMode blendMode);
        
        const std::shared_ptr<ShaderProgram>& GetDefaultShaderProgram();
        const std::shared_ptr<ShaderProgram>& GetDefault2DShaderProgram();
        const std::shared_ptr<ShaderProgram>& GetDefaultUIShaderProgram();
        
        GLuint CreateVertexBuffer(const std::vector<float>& vector);
        GLuint CreateIndexBuffer(const std::vector<uint32_t>& indices);
        
    private:
        Rect m_viewport;
        std::shared_ptr<ShaderProgram> m_defaultShaderProgram;
        std::shared_ptr<ShaderProgram> m_default2DshaderProgram;
        std::shared_ptr<ShaderProgram> m_defaultUIshaderProgram;
        std::unordered_map<ShaderKey, std::shared_ptr<ShaderProgram>, ShaderKeyHash> m_shaderCache;
    };
}
