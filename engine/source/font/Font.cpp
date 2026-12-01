#include "Font.h"

namespace eng
{
    int Font::GetSize() const
    {
        return m_size;
    }

    const GlyphDescription& Font::GetGlyphDescription(char asciiCode) const
    {
        return m_descriptions[static_cast<unsigned int>(asciiCode)];
    }

    const Texture& Font::GetTexture(char asciiCode) const
    {
        return *m_texture.get();
    }
}
