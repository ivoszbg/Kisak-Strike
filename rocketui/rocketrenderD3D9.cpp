#include "rocketrenderD3D9.h"

// The dxvk-native windows headers define 'interface' as 'struct' for COM
// Undefine it here to avoid conflicts with RmlUi C++ code
#ifdef interface
#undef interface
#endif

#include <tier0/dbg.h>
#include <tier0/platform.h>

#include <RmlUi/Core.h>

RocketRenderD3D9 RocketRenderD3D9::m_Instance;

RocketRenderD3D9::RocketRenderD3D9()
    : m_pDevice( nullptr )
    , m_pStateBlock( nullptr )
    , m_width( 0 ), m_height( 0 )
    , m_scissorEnabled( false )
    , m_scissorX( 0 ), m_scissorY( 0 ), m_scissorW( 0 ), m_scissorH( 0 )
{
}

RocketRenderD3D9::~RocketRenderD3D9()
{
    Shutdown();
}

bool RocketRenderD3D9::Initialize( IDirect3DDevice9 *pDevice )
{
    if ( !pDevice )
        return false;

    m_pDevice = pDevice;

    // Create state block for save/restore
    if ( FAILED( m_pDevice->CreateStateBlock( D3DSBT_ALL, &m_pStateBlock ) ) )
    {
        Warning( "RocketUI: Failed to create D3D9 state block\n" );
        return false;
    }

    return true;
}

void RocketRenderD3D9::Shutdown()
{
    if ( m_pStateBlock )
    {
        m_pStateBlock->Release();
        m_pStateBlock = nullptr;
    }
    m_pDevice = nullptr;
}

void RocketRenderD3D9::BeginFrame()
{
    if ( !m_pDevice || !m_pStateBlock )
        return;

    // Capture current (game) D3D9 state so we can restore it after UI rendering
    m_pStateBlock->Capture();

    // Disable depth/stencil that could interfere with 2D UI
    m_pDevice->SetRenderState( D3DRS_ZENABLE, D3DZB_FALSE );
    m_pDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
    m_pDevice->SetRenderState( D3DRS_STENCILENABLE, FALSE );

    // Set up alpha blending for UI
    m_pDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
    m_pDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
    m_pDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
    m_pDevice->SetRenderState( D3DRS_BLENDOP, D3DBLENDOP_ADD );
    m_pDevice->SetRenderState( D3DRS_SEPARATEALPHABLENDENABLE, FALSE );
    m_pDevice->SetRenderState( D3DRS_SRGBWRITEENABLE, FALSE );

    // No culling, no lighting
    m_pDevice->SetRenderState( D3DRS_CULLMODE, D3DCULL_NONE );
    m_pDevice->SetRenderState( D3DRS_LIGHTING, FALSE );

    // No fog
    m_pDevice->SetRenderState( D3DRS_FOGENABLE, FALSE );

    // Set up orthographic projection
    // Maps screen space (0,w)x(0,h) to clip space (-1,1)x(-1,1) with Y flipped
    D3DMATRIX proj = {
        2.0f / m_width,  0.0f,              0.0f,  0.0f,
        0.0f,           -2.0f / m_height,   0.0f,  0.0f,
        0.0f,            0.0f,              1.0f,  0.0f,
       -1.0f,            1.0f,              0.0f,  1.0f
    };
    m_pDevice->SetTransform( D3DTS_PROJECTION, &proj );

    // Identity view matrix
    D3DMATRIX identity = {
        1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1
    };
    m_pDevice->SetTransform( D3DTS_VIEW, &identity );
    m_pDevice->SetTransform( D3DTS_WORLD, &identity );

    // Set texture stage states for modulated rendering
    m_pDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
    m_pDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
    m_pDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
    m_pDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
    m_pDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
    m_pDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
    m_pDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_DISABLE );
    m_pDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );

    // Set samplers for point+linear filtering
    for ( int i = 0; i < 4; i++ )
    {
        m_pDevice->SetSamplerState( i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
        m_pDevice->SetSamplerState( i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );
        m_pDevice->SetSamplerState( i, D3DSAMP_MIPFILTER, D3DTEXF_NONE );
        m_pDevice->SetSamplerState( i, D3DSAMP_ADDRESSU,  D3DTADDRESS_CLAMP );
        m_pDevice->SetSamplerState( i, D3DSAMP_ADDRESSV,  D3DTADDRESS_CLAMP );
        m_pDevice->SetSamplerState( i, D3DSAMP_ADDRESSW,  D3DTADDRESS_CLAMP );
    }

    // Scissor test initially off
    m_pDevice->SetRenderState( D3DRS_SCISSORTESTENABLE, FALSE );
}

void RocketRenderD3D9::EndFrame()
{
    if ( !m_pDevice || !m_pStateBlock )
        return;

    // Restore game's D3D9 state
    m_pStateBlock->Apply();
}

void RocketRenderD3D9::RenderGeometry( Rml::Vertex *vertices, int num_vertices,
                                        int *indices, int num_indices,
                                        Rml::TextureHandle texture,
                                        const Rml::Vector2f &translation )
{
    if ( !m_pDevice )
        return;

    // Apply translation
    if ( translation.x != 0.0f || translation.y != 0.0f )
    {
        D3DMATRIX world = {
            1,0,0,0,  0,1,0,0,  0,0,1,0,  translation.x,translation.y,0,1
        };
        m_pDevice->SetTransform( D3DTS_WORLD, &world );
    }
    else
    {
        D3DMATRIX identity = {
            1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1
        };
        m_pDevice->SetTransform( D3DTS_WORLD, &identity );
    }

    // Set texture
    if ( texture )
    {
        IDirect3DTexture9 *pTex = reinterpret_cast<IDirect3DTexture9 *>( texture );
        m_pDevice->SetTexture( 0, pTex );
    }
    else
    {
        m_pDevice->SetTexture( 0, nullptr );
    }

    // Set scissor rect if enabled
    if ( m_scissorEnabled )
    {
        RECT rect = { m_scissorX, m_scissorY, m_scissorX + m_scissorW, m_scissorY + m_scissorH };
        m_pDevice->SetScissorRect( &rect );
        m_pDevice->SetRenderState( D3DRS_SCISSORTESTENABLE, TRUE );
    }

    // FVF with position (xyz), diffuse color, and one set of texture coords
    const DWORD fvf = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
    m_pDevice->SetFVF( fvf );

    // Build interleaved vertex buffer in stack memory
    // Each vertex: 3 floats (pos) + 1 DWORD (color) + 2 floats (uv) = 24 bytes
    struct VERTEX { float x, y, z; DWORD color; float u, v; };
    VERTEX *vb = (VERTEX*)stackalloc( num_vertices * sizeof( VERTEX ) );
    if ( !vb )
        return;

    for ( int i = 0; i < num_vertices; i++ )
    {
        vb[i].x     = vertices[i].position.x;
        vb[i].y     = vertices[i].position.y;
        vb[i].z     = 0.0f;
        vb[i].color = D3DCOLOR_ARGB( vertices[i].colour.alpha,
                                     vertices[i].colour.red,
                                     vertices[i].colour.green,
                                     vertices[i].colour.blue );
        vb[i].u     = vertices[i].tex_coord.x;
        vb[i].v     = vertices[i].tex_coord.y;
    }

    // Draw indexed triangles
    m_pDevice->DrawIndexedPrimitiveUP(
        D3DPT_TRIANGLELIST,
        0,                    // min vertex index
        num_vertices,         // number of vertices
        num_indices / 3,      // primitive count
        indices,              // index data
        D3DFMT_INDEX32,       // 32-bit indices
        vb,                   // vertex data
        sizeof( VERTEX )      // vertex stride
    );

    // Clean up scissor if we enabled it
    if ( m_scissorEnabled )
    {
        m_pDevice->SetRenderState( D3DRS_SCISSORTESTENABLE, FALSE );
    }

    // Unbind texture to avoid state leaking to game
    if ( texture )
    {
        m_pDevice->SetTexture( 0, nullptr );
    }
}

Rml::CompiledGeometryHandle RocketRenderD3D9::CompileGeometry(
    Rml::Vertex *vertices, int num_vertices, int *indices, int num_indices,
    Rml::TextureHandle texture )
{
    return 0;
}

void RocketRenderD3D9::RenderCompiledGeometry(
    Rml::CompiledGeometryHandle geometry, const Rml::Vector2f &translation )
{
}

void RocketRenderD3D9::ReleaseCompiledGeometry(
    Rml::CompiledGeometryHandle geometry )
{
}

void RocketRenderD3D9::EnableScissorRegion( bool enable )
{
    m_scissorEnabled = enable;
}

void RocketRenderD3D9::SetScissorRegion( int x, int y, int width, int height )
{
    m_scissorX = x;
    m_scissorY = y;
    m_scissorW = width;
    m_scissorH = height;
}

// -- Texture management ----------------------------------------------------

#pragma pack(1)
struct TGAHeader
{
    char  idLength;
    char  colourMapType;
    char  dataType;
    short int colourMapOrigin;
    short int colourMapLength;
    char  colourMapDepth;
    short int xOrigin;
    short int yOrigin;
    short int width;
    short int height;
    char  bitsPerPixel;
    char  imageDescriptor;
};
#pragma pack()

bool RocketRenderD3D9::LoadTexture( Rml::TextureHandle &texture_handle,
                                     Rml::Vector2i &texture_dimensions,
                                     const Rml::String &source )
{
    Rml::FileInterface *file_interface = Rml::GetFileInterface();
    Rml::FileHandle file_handle = file_interface->Open( source );
    if ( !file_handle )
        return false;

    file_interface->Seek( file_handle, 0, SEEK_END );
    size_t buffer_size = file_interface->Tell( file_handle );
    file_interface->Seek( file_handle, 0, SEEK_SET );

    if ( buffer_size <= sizeof( TGAHeader ) )
    {
        file_interface->Close( file_handle );
        return false;
    }

    char *buffer = new char[buffer_size];
    file_interface->Read( buffer, buffer_size, file_handle );
    file_interface->Close( file_handle );

    TGAHeader header;
    memcpy( &header, buffer, sizeof( TGAHeader ) );

    if ( header.dataType != 2 )
    {
        Rml::Log::Message( Rml::Log::LT_ERROR, "Only 24/32bit uncompressed TGAs are supported." );
        delete[] buffer;
        return false;
    }

    int color_mode = header.bitsPerPixel / 8;
    if ( color_mode < 3 )
    {
        Rml::Log::Message( Rml::Log::LT_ERROR, "Only 24 and 32bit textures are supported" );
        delete[] buffer;
        return false;
    }

    // Convert TGA BGR(A) to D3D9 A8R8G8B8 (byte order: B,G,R,A)
    int image_size = header.width * header.height * 4;
    unsigned char *image_dest = new unsigned char[image_size];
    const char *image_src = buffer + sizeof( TGAHeader );

    for ( long y = 0; y < header.height; y++ )
    {
        long src_row = y * header.width * color_mode;
        long dst_row = ( ( header.imageDescriptor & 32 ) != 0 )
                           ? y
                           : ( header.height - y - 1 );
        dst_row *= header.width * 4;

        for ( long x = 0; x < header.width; x++ )
        {
            long si = src_row + x * color_mode;
            long di = dst_row + x * 4;
            image_dest[di    ] = image_src[si    ]; // B
            image_dest[di + 1] = image_src[si + 1]; // G
            image_dest[di + 2] = image_src[si + 2]; // R
            image_dest[di + 3] = ( color_mode == 4 ) ? image_src[si + 3] : (char)255; // A
        }
    }

    texture_dimensions.x = header.width;
    texture_dimensions.y = header.height;

    bool success = GenerateTexture( texture_handle, image_dest, texture_dimensions );

    delete[] image_dest;
    delete[] buffer;
    return success;
}

bool RocketRenderD3D9::GenerateTexture( Rml::TextureHandle &texture_handle,
                                         const Rml::byte *source,
                                         const Rml::Vector2i &source_dimensions )
{
    if ( !m_pDevice )
        return false;

    IDirect3DTexture9 *pTex = nullptr;

    HRESULT hr = m_pDevice->CreateTexture(
        source_dimensions.x, source_dimensions.y,
        1,                                       // mip levels
        0,                                       // usage
        D3DFMT_A8R8G8B8,                         // format (matches our source byte order)
        D3DPOOL_MANAGED,
        &pTex,
        nullptr );

    if ( FAILED( hr ) || !pTex )
        return false;

    // Upload pixel data
    D3DLOCKED_RECT lockedRect;
    if ( SUCCEEDED( pTex->LockRect( 0, &lockedRect, nullptr, 0 ) ) )
    {
        unsigned char *pDst = (unsigned char *)lockedRect.pBits;
        int srcStride = source_dimensions.x * 4;

        for ( int y = 0; y < source_dimensions.y; y++ )
        {
            memcpy( pDst + y * lockedRect.Pitch,
                    source + y * srcStride,
                    srcStride );
        }

        pTex->UnlockRect( 0 );
    }

    texture_handle = reinterpret_cast<Rml::TextureHandle>( pTex );
    return true;
}

void RocketRenderD3D9::ReleaseTexture( Rml::TextureHandle texture )
{
    if ( texture )
    {
        IDirect3DTexture9 *pTex = reinterpret_cast<IDirect3DTexture9 *>( texture );
        pTex->Release();
    }
}

void RocketRenderD3D9::SetTransform( const Rml::Matrix4f *transform )
{
    if ( !m_pDevice )
        return;

    if ( transform )
    {
        // RmlUi Matrix4f is column-major, D3DMATRIX is row-major
        // Transpose the matrix
        D3DMATRIX mat;
        for ( int i = 0; i < 4; i++ )
            for ( int j = 0; j < 4; j++ )
                mat.m[j][i] = transform->data()[i * 4 + j];  // transpose
        m_pDevice->SetTransform( D3DTS_WORLD, &mat );
    }
    else
    {
        D3DMATRIX identity = {
            1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1
        };
        m_pDevice->SetTransform( D3DTS_WORLD, &identity );
    }
}
