#include "../Math.hpp"
#include "Loading.hpp"
#include "Types.hpp"

namespace
{
    using QuadUVs = dtl::array<TextureUV, 4>;

    constexpr dtl::array<QuadUVs, 3> WAVE_UVS = {{
        QuadUVs{{{7, 16}, {7, 31}, {0, 16}, {0, 31}}},
        QuadUVs{{{8, 0}, {8, 15}, {23, 0}, {23, 15}}},
        QuadUVs{{{23, 0}, {23, 15}, {8, 0}, {8, 15}}},
    }};
    constexpr RGB8 WAVE_COLOR{0x80, 0x80, 0x80};

    struct WaveMaterial
    {
        uint16_t tpage;
        uint16_t clut;
        dtl::array<QuadUVs, 3> uvs;
    };

    struct WaveEdge
    {
        SVector left;
        SVector right;
    };

    [[gnu::optimize("Os")]]
    WaveMaterial getWaveMaterial(const ModelComponent& texture)
    {
        WaveMaterial material;
        material.tpage = texture.pixelPage | 0x20;
        material.clut  = texture.clutPage + 0x40;
        for (int32_t band = 0; band < 3; ++band) {
            for (int32_t i = 0; i < 4; ++i) {
                const auto& source = WAVE_UVS[band][i];
                auto& uv           = material.uvs[band][i];
                uv.u               = source.u + texture.pixelOffsetX;
                uv.v               = source.v + texture.pixelOffsetY;
            }
        }
        return material;
    }

    void setWaveTransform(SVector& rotation, Vector* scale, const EFEInstance& instance)
    {
        Matrix view;
        Matrix transform;
        transform.t = instance.position;
        libgte_RotMatrixYXZ(&rotation, &transform);
        libgte_ScaleMatrix(&transform, scale);
        libgs_GsMulCoord0(&libgs_REFERENCE_MATRIX, &transform, &view);
        libgs_GsSetLightMatrix(&transform);
        libgs_GsSetLsMatrix(&view);
    }

    constexpr int32_t FIRST_RADIUS = 200;
    constexpr int32_t RADIUS_STEP  = 100;

    // Only the phase changes between strips. Their radial amplitude profile is fixed.
    constexpr auto WAVE_AMPLITUDES = [] {
        dtl::array<int16_t, 28> amplitudes{};
        for (int32_t i = 0; i < amplitudes.size(); ++i) {
            const int32_t radius = FIRST_RADIUS + i * RADIUS_STEP;
            if (radius <= 750)
                amplitudes[i] = interpolateClamped(FIRST_RADIUS, 750, radius, 200, 250);
            else if (radius <= 2250)
                amplitudes[i] = interpolateClamped(750, 2250, radius, 250, 125);
            else
                amplitudes[i] = interpolateClamped(2250, 3000, radius, 125, 10);
        }
        return amplitudes;
    }();

    const QuadUVs& getWaveUVs(const WaveMaterial& material, int32_t sample)
    {
        if (sample == 1) return material.uvs[1];
        if (sample == WAVE_AMPLITUDES.size() - 1) return material.uvs[2];
        return material.uvs[0];
    }

    WaveEdge getWaveEdge(int32_t sample, int32_t phase)
    {
        const int32_t radius    = FIRST_RADIUS + sample * RADIUS_STEP;
        const int32_t amplitude = WAVE_AMPLITUDES[sample];
        const auto height =
            static_cast<int16_t>(((amplitude * libgte_rsin(phase + radius * 4)) >> 12) - amplitude - 200);
        const auto halfWidth = static_cast<int16_t>(radius / 5);
        const auto z         = static_cast<int16_t>(radius);
        return {{static_cast<int16_t>(-halfWidth), height, z}, {halfWidth, height, z}};
    }

    void drawWaveSegment(WaveEdge& current, WaveEdge& previous, const QuadUVs& uv, const WaveMaterial& material)
    {
        auto* quad = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        int32_t interpolation;
        int32_t flag;
        const auto depth = libgte_RotTransPers4(&current.left,
                                                &current.right,
                                                &previous.left,
                                                &previous.right,
                                                reinterpret_cast<int32_t*>(&quad->x0),
                                                reinterpret_cast<int32_t*>(&quad->x1),
                                                reinterpret_cast<int32_t*>(&quad->x2),
                                                reinterpret_cast<int32_t*>(&quad->x3),
                                                &interpolation,
                                                &flag);
        if (flag < 0) return;

        libgpu_SetPolyFT4(quad);
        libgpu_SetSemiTrans(quad, 1);
        quad->r0    = WAVE_COLOR.red;
        quad->g0    = WAVE_COLOR.green;
        quad->b0    = WAVE_COLOR.blue;
        quad->clut  = material.clut;
        quad->tpage = material.tpage;
        quad->u0    = uv[0].u;
        quad->v0    = uv[0].v;
        quad->u1    = uv[1].u;
        quad->v1    = uv[1].v;
        quad->u2    = uv[2].u;
        quad->v2    = uv[2].v;
        quad->u3    = uv[3].u;
        quad->v3    = uv[3].v;
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + (depth >> 2), quad);
        libgs_GsSetWorkBase(quad + 1);
    }
} // namespace

extern "C" [[gnu::optimize("Os")]]
void EFE_ENTRY(renderRadialWaves)()
{
    auto* scale           = EFEOperands::popPointer<Vector>();
    const auto& instance  = *reinterpret_cast<const EFEInstance*>(EFE_INSTANCE_BASE);
    const auto material   = getWaveMaterial(*EFE_CURRENT_SLOT->model);
    auto rotation         = EFEHelpers::toShortVector(instance.rotation.data());
    const auto framePhase = -400 * instance.frame;
    for (int32_t strip = 0; strip < 6; ++strip) {
        rotation.y += 682;
        setWaveTransform(rotation, scale, instance);
        const auto phase = framePhase + strip * 777;
        WaveEdge previous{};
        for (int32_t sample = 0; sample < WAVE_AMPLITUDES.size(); ++sample) {
            auto current = getWaveEdge(sample, phase);
            if (sample != 0) drawWaveSegment(current, previous, getWaveUVs(material, sample), material);
            previous = current;
        }
    }
}
