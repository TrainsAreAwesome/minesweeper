#version 460

layout (binding = 0) uniform uniform_in {
    mat4 model;
    mat4 view;
    mat4 projection;
} ubo;

layout(location = 0) in vec3 pos_in;
layout(location = 1) in vec3 colour_in;

layout(location = 0) out vec3 colour_frag;

void main(){

    gl_Position = ubo.projection * ubo.view * ubo.model * vec4(pos_in, 1.0);
    colour_frag = colour_in;
}