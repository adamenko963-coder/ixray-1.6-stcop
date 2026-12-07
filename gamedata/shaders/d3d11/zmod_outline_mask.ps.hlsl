// ZMOD outline: silhouette mask, writes the outline colour
#include "common.hlsli"

uniform float4 zmod_outline_color;

float4 main(float4 hpos : SV_POSITION) : SV_Target
{
    return float4(zmod_outline_color.rgb, 1.0f);
}
