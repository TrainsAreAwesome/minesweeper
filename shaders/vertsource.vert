#version 460

layout (binding = 0) uniform uniform_in {
    mat4 model;
    mat4 view;
    mat4 projection;
} ubo;

layout (location = 1) out uint texture_id;
layout (location = 0) out vec2 texCoordFrag;

layout(location = 0) in uint tex_id;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec2 pos_in;

void main(){
    gl_Position = ubo.model * ubo.view * ubo.projection * vec4(pos_in, 0.0, 1.0);
    texCoordFrag = uv;
    texture_id = tex_id;
}