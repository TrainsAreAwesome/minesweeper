#version 460

layout(location = 0) in vec2 texCoordFrag;

layout(location = 1) in flat uint texture_id;

layout(location = 0) out vec4 outColor;
layout(binding = 1) uniform sampler2D texSampler[13];

void main(){

    outColor = texture(texSampler[texture_id], texCoordFrag);
}