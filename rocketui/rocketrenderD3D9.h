#ifndef KISAKSTRIKE_ROCKETRENDER_D3D9_H
#define KISAKSTRIKE_ROCKETRENDER_D3D9_H

#include <RmlUi/Core/RenderInterface.h>
#include <d3d9.h>

class RocketRenderD3D9 : public Rml::RenderInterface
{
public:
    static RocketRenderD3D9 m_Instance;

    RocketRenderD3D9();
    ~RocketRenderD3D9();

    bool Initialize( IDirect3DDevice9 *pDevice );
    void Shutdown();

    void SetScreenSize( int width, int height ) { m_width = width; m_height = height; }

    void BeginFrame();
    void EndFrame();

    // RmlUi RenderInterface
    void RenderGeometry( Rml::Vertex *vertices, int num_vertices, int *indices, int num_indices,
                         Rml::TextureHandle texture, const Rml::Vector2f &translation ) override;

    Rml::CompiledGeometryHandle CompileGeometry( Rml::Vertex *vertices, int num_vertices,
                                                 int *indices, int num_indices,
                                                 Rml::TextureHandle texture ) override;

    void RenderCompiledGeometry( Rml::CompiledGeometryHandle geometry,
                                 const Rml::Vector2f &translation ) override;

    void ReleaseCompiledGeometry( Rml::CompiledGeometryHandle geometry ) override;

    void EnableScissorRegion( bool enable ) override;
    void SetScissorRegion( int x, int y, int width, int height ) override;

    bool LoadTexture( Rml::TextureHandle &texture_handle, Rml::Vector2i &texture_dimensions,
                      const Rml::String &source ) override;

    bool GenerateTexture( Rml::TextureHandle &texture_handle, const Rml::byte *source,
                          const Rml::Vector2i &source_dimensions ) override;

    void ReleaseTexture( Rml::TextureHandle texture ) override;

    void SetTransform( const Rml::Matrix4f *transform ) override;

private:
    IDirect3DDevice9      *m_pDevice;
    IDirect3DStateBlock9  *m_pStateBlock;
    int                    m_width;
    int                    m_height;
    bool                   m_scissorEnabled;
    int                    m_scissorX, m_scissorY, m_scissorW, m_scissorH;
};

#endif
