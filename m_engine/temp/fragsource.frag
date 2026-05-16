#version 460

layout(location = 0) in vec3 colour_frag;
layout(location = 0) out vec4 outColor;

void main(){
    outColor = vec4(colour_frag, 1.0);
}