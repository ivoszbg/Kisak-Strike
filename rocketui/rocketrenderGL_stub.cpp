#include "rocketrender.h"
#include <RmlUi/Core/RenderInterface.h>

#include "togl/rendermechanism.h"

RocketRender RocketRender::m_Instance;

RocketRender::RocketRender()
{
}

void RocketRender::PrepareGLState()
{
}

void RocketRender::RenderGeometry( Rml::Vertex *vertices, int num_vertices, int *indices, int num_indices, Rml::TextureHandle texture, const Rml::Vector2f &translation )
{
}

Rml::CompiledGeometryHandle RocketRender::CompileGeometry( Rml::Vertex *vertices, int num_vertices, int *indices, int num_indices, Rml::TextureHandle texture )
{
    return (Rml::CompiledGeometryHandle)0;
}

void RocketRender::EnableScissorRegion( bool enable )
{
}

void RocketRender::SetScissorRegion( int x, int y, int width, int height )
{
}

bool RocketRender::LoadTexture( Rml::TextureHandle &texture_handle, Rml::Vector2i &texture_dimensions, const Rml::String &source )
{
    texture_handle = (Rml::TextureHandle)1;
    return true;
}

bool RocketRender::GenerateTexture( Rml::TextureHandle &texture_handle, const Rml::byte *source, const Rml::Vector2i &source_dimensions )
{
    texture_handle = (Rml::TextureHandle)1;
    return true;
}

void RocketRender::ReleaseTexture( Rml::TextureHandle texture_handle )
{
}

void RocketRender::SetTransform( const Rml::Matrix4f *transform )
{
}
