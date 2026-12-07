// ZMOD outline: silhouette mask vertex shader (all vertex layouts)
#include "common.hlsli"
#include "skin.hlsli"

struct v_zmod_model
{
    float4 P : POSITION;
    float3 N : NORMAL;
    float3 T : TANGENT;
    float3 B : BINORMAL;
    float2 tc : TEXCOORD0;
};

struct v2p_zmod
{
    float4 hpos : SV_POSITION;
};

v2p_zmod zmod_out(float4 P)
{
    v2p_zmod o;
    o.hpos = mul(m_WVP, float4(P.xyz, 1.0f));
    return o;
}

#ifdef SKIN_NONE
v2p_zmod main(v_zmod_model v)
{
    return zmod_out(v.P);
}
#endif

#ifdef SKIN_0
v2p_zmod main(v_model_skinned_0 v)
{
    return zmod_out(skinning_0(v).P);
}
#endif

#ifdef SKIN_1
v2p_zmod main(v_model_skinned_1 v)
{
    return zmod_out(skinning_1(v).P);
}
#endif

#ifdef SKIN_2
v2p_zmod main(v_model_skinned_2 v)
{
    return zmod_out(skinning_2(v).P);
}
#endif

#ifdef SKIN_3
v2p_zmod main(v_model_skinned_3 v)
{
    return zmod_out(skinning_3(v).P);
}
#endif

#ifdef SKIN_4
v2p_zmod main(v_model_skinned_4 v)
{
    return zmod_out(skinning_4(v).P);
}
#endif
