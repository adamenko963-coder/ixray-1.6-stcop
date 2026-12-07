// ZMOD outline: edge detection over the silhouette mask
#include "common.hlsli"

Texture2D s_zmod_mask;
uniform float4 zmod_outline_params; // x - width in pixels, y - fill alpha

float4 main(float2 tc : TEXCOORD0, float4 col : COLOR, float4 pos : SV_POSITION) : SV_Target
{
    int2 p = int2(pos.xy);
    float4 c = s_zmod_mask.Load(int3(p, 0));

    // inside the object: faint fill, so it is visible through grass
    if (c.a > 0.5f)
        return float4(c.rgb, zmod_outline_params.y);

    // outside: look around for the object
    float4 best = float4(0.0f, 0.0f, 0.0f, 0.0f);
    int r = clamp(int(zmod_outline_params.x), 1, 6);

    [loop]
    for (int y = -r; y <= r; ++y)
    {
        [loop]
        for (int x = -r; x <= r; ++x)
        {
            if (x * x + y * y > r * r)
                continue;
            float4 s = s_zmod_mask.Load(int3(p + int2(x, y), 0));
            if (s.a > best.a)
                best = s;
        }
    }

    if (best.a < 0.5f)
        discard;

    return float4(best.rgb, 1.0f);
}
