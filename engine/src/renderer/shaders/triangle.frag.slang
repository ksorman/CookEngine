[[vk::binding(1, 0)]]
Sampler2D<float4> textureAlbedo;

[shader("fragment")]
float4 main([[vk::location(0)]] float2 tc : TEXCOORD0) : SV_Target
{
    return textureAlbedo.Sample(tc);
}
