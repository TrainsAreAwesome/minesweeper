//-----
//m_engine .h header file
//-----


//safety
#pragma once

//Include basic libraries
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>


//Include vulkan, glfw and cglm
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_INCLUDE_VULKAN
#include "C:\VulkanSDK\1.3.290.0\Include\vulkan\vulkan.h"
// #include <vulkan/vulkan.h>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
// #include "D:\msys64\ucrt64\include\GLFW\glfw3.h" //ive got this here so vscode autocomplete works

#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "./lib/cglm/include/cglm/cglm.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>


// #define MINIAUDIO_IMPLEMENTATION
// #include "./miniaudio.h"


#define NUMBER_OF_QUEUES 3
#define MAX_UINT_32 2147483647

#define M_ENGINE_AMOUNT_ATTACHMENT_DESCRIPTIONS 2

//Success / failure
#define M_ENGINE_SUCCESS 0
#define M_ENGINE_FAILURE 1

//Command buffer types
#define M_ENGINE_COMMAND_BUFFER_GRAPHICS 1
#define M_ENGINE_COMMAND_BUFFER_TRANSFER 2

//Builtin vertex buffer types
#define M_ENGINE_VERTEX_BUFFER_TYPE_CPU_VISIBLE 1
#define M_ENGINE_VERTEX_BUFFER_TYPE_HIGH_PERFORMANCE 2

#define M_ENGINE_WASTE_BUFFER_CONTAINER_SIZE 20 //Size of the waste buffer array

//Vertex formats for builtin pipelines
//2d vertex formats
typedef struct {
    vec2 pos;
    vec3 colour;
    vec2 tex_coord;
} m_engine_2d_colour_texture_vertex;

typedef struct {
    vec2 pos;
    vec3 colour;
} m_engine_2d_colour_vertex;

typedef struct {
    vec2 pos;
    vec2 tex_coord;
} m_engine_2d_texture_vertex;

//3d vertex formats
typedef struct {
    vec3 pos;
    vec3 colour;
    vec2 tex_coord;
} m_engine_3d_colour_texture_vertex;

typedef struct {
    vec3 pos;
    vec3 colour;
} m_engine_3d_colour_vertex;

typedef struct {
    vec3 pos;
    vec2 tex_coord;
} m_engine_3d_texture_vertex;


//Uniform format for builtin ui pipeline
typedef struct {
    mat4 model;
    mat4 view;
    mat4 projection;
} m_engine_pipeline_uniform;


//If you want to determine if a value is set or not, but 0 is also a valid value
typedef struct {
    uint8_t doesValueExist;
    uint32_t value;
} exist;


//Stores indices for each vulkan queue family the engine uses
//As 0 is a valid index, "exist" values are used to differentiate between 0 and undefined
typedef struct {
    exist graphics_family;
    exist present_family;
    exist transfer_family;
} m_queue_family_indices;


//stores details about the setups swapchain support
typedef struct {
    VkSurfaceCapabilitiesKHR capabilities;
    VkSurfaceFormatKHR* formats;
    uint32_t format_count;
    VkPresentModeKHR* present_modes;
    uint32_t present_mode_count;
} swapchain_support_details;



//-----
//stores global engine stuff (mostly vulkan things)
//-----


typedef struct {

    //Basics
    VkInstance instance;
    VkPhysicalDevice physical_device;
    VkDevice device;

    //Window and surface
    GLFWwindow* window;
    VkSurfaceKHR surface;

    uint32_t target_x_resolution;
    uint32_t target_y_resolution;

    //Time
    double time_elapsed; //Total time elapsed
    double old_time_elapsed; //Used in FPS calculation, dont use this
    uint64_t total_frames_elapsed; //Total number of elapsed frames over entire programme lifetime
    uint64_t fps; //FPS over the last second of time
    uint64_t fps_calculating; //This wont have a valid FPS number, its used to count frames over a 1 second period
    double delta_time;
    double time_since_last_second;

    char* window_name;

    //Swapchain
    VkSwapchainKHR swapchain;
    VkImage* swapchain_images;
    uint32_t swapchain_image_count;
    VkFormat swapchain_image_format;
    VkExtent2D swapchain_image_extent;
    VkImageView* swapchain_image_views;
    swapchain_support_details swapchain_support;
    VkFramebuffer* swapchain_framebuffers;

    VkClearValue clear_values[2];

    uint8_t has_framebuffer_been_resized;
    uint8_t internal_framebuffer_resize;

    //synchronisation
    VkSemaphore* image_available_semaphores;
    VkSemaphore* render_finished_semaphores;
    VkFence* in_flight_fences;

    uint32_t max_frames_in_flight;

    uint32_t current_frame; //current swapchain image we are rendering to
    uint32_t current_frame_in_flight; //current frame in flight

    //depth buffer
    VkImage depth_image;
    VkImageView depth_image_view;
    VkDeviceMemory depth_image_device_memory;
    VkFormat depth_format;
    
    //Queues
    m_queue_family_indices* queue_indices; //the queues for the gpu
    VkQueue graphics_queue;
    VkQueue present_queue;
    VkQueue transfer_queue;

    //Command pools
    VkCommandPool graphics_command_pool;
    VkCommandPool transfer_command_pool;

    //Framebuffers and render pass
    VkRenderPass render_pass;
    
    //Mouse position
    double mouse_x_pos, mouse_y_pos;
    double mouse_old_x_pos, mouse_old_y_pos;

    uint8_t mouse_button_1, mouse_button_2;
    uint8_t old_mouse_button_1, old_mouse_button_2;

    //Scroll wheel
    double scroll_wheel_x_offset, scroll_wheel_y_offset;
    double old_scroll_wheel_x_offset, old_scroll_wheel_y_offset;

} m_engine_context;


//-----
//other stuff (mostly helper things)
//-----


typedef struct {
    
    vec3 pos; //World position
    vec3 front; //Front vector
    vec3 up; //Up vector
    vec3 right; //Right vector

    float fov;

    float control_speed; //Speed you specify, in units/second
    float speed_per_frame; //Speed calculated by the engine, dont use this

    float yaw; //Something?
    float pitch;

    uint8_t movement_locked; //Set to 1 to lock camera position
    uint8_t direction_locked; //Set to 1 to lock camera direction

    uint8_t first_mouse; //Used to prevent camera going crazy when the window is first focussed
    float last_x;
    float last_y;

    float sensitivity;

} m_engine_camera;



//helper for storing textures
typedef struct {

    VkImage texture_image;
    VkImageView texture_image_view;
    VkDeviceMemory texture_device_memory;
    
    VkSampler texture_sampler;

} m_engine_texture;


//Struct used to hold various shader info
typedef struct {

    VkShaderModule vertex_shader_module; //Module that stores vertex shader
    VkShaderModule fragment_shader_module; //Module that stores fragment shader

    VkPipelineShaderStageCreateInfo _internal_shader_pipeline_stage_create_info[2]; //Internal engine value that stores info for later pipeline creation. Index 0 = vertex shader, index 1 = fragment shader

} m_engine_shaders;


//VRAM buffer
typedef struct {
    VkBuffer buffer;
    VkDeviceMemory buffer_memory;
    VkDeviceSize size;
} m_engine_buffer;


//Waste container for unneded buffers. In an operation that produces an unneded staging buffer, it will be added to this. After the transfer opteration is complete, you can call the function to clear this waste
typedef struct {
    m_engine_buffer buffers[M_ENGINE_WASTE_BUFFER_CONTAINER_SIZE];
    uint32_t count;
    void* next;
} m_engine_waste_buffer_container;


//Stores info about a graphics pipeline
typedef struct {
    m_engine_shaders shaders; //Shader stuff

    //Pipeline
    VkGraphicsPipelineCreateInfo pipeline_create_info;
    VkPipeline graphics_pipeline;

    //Pipeline layout
    VkPipelineLayoutCreateInfo pipeline_layout_create_info;
    VkPipelineLayout pipeline_layout;

    //Descriptor stuff
    VkDescriptorSetLayout descriptor_set_layout;
    VkDescriptorPool descriptor_pool;
    VkDescriptorSet* descriptor_sets; //One for each frame in flight

    //Create infos
    VkPipelineVertexInputStateCreateInfo vertex_input_create_info;

    VkPipelineInputAssemblyStateCreateInfo input_assebly_create_info; //Fixed function stages
    VkPipelineViewportStateCreateInfo viewport_create_info;
    VkPipelineRasterizationStateCreateInfo rasteriser_create_info;
    VkPipelineMultisampleStateCreateInfo multisample_create_info;
    
    VkPipelineDepthStencilStateCreateInfo depth_stencil_create_info; //Colours i think
    VkPipelineColorBlendAttachmentState colour_blend_attachment_state;
    VkPipelineColorBlendStateCreateInfo color_blending;
    
    VkPipelineDynamicStateCreateInfo dynamic_state_create_info; //Other

} m_engine_pipeline;


//this just needs to exist here
extern const char* const* validationLayers;

//-----
//External functions
//-----

//Context
int m_engine_context_create(m_engine_context* context_to_create);
int m_engine_context_destroy(m_engine_context* context_to_destroy);

int m_engine_set_window_icon(m_engine_context* context, char* image_path);

//Use this function as the condition in the update loop. Will return 0 if the window should close, 1 otherwise. Also polls events, and calculates FPS
int m_engine_update_context(m_engine_context* context);

//Graphics pipeline

int m_engine_get_graphics_pipeline_base(m_engine_context* context, m_engine_pipeline* pipeline);
int m_engine_create_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_shaders* shaders);

int m_engine_destroy_pipeline(m_engine_context* context, m_engine_pipeline* pipeline);

int m_engine_start_render_pass(m_engine_context* context, VkCommandBuffer command_buffer);
void m_engine_set_clear_colour(m_engine_context* context, float r, float g, float b);
int m_engine_bind_graphics_pipeline(m_engine_context* context, VkCommandBuffer command_buffer, m_engine_pipeline* pipeline);

int m_engine_end_render_pass(m_engine_context* context, VkCommandBuffer command_buffer);

int m_engine_update_current_frame_in_flight(m_engine_context* context);

int m_engine_start_rendering(m_engine_context* context, VkCommandBuffer command_buffer);

int m_engine_present_graphics(m_engine_context* context);

int _m_internal_recreate_swapchain(m_engine_context* context);

//Creating custom pipelines
int m_engine_create_texture_mvp_graphics_pipeline_descriptor_set_layout(m_engine_context* context, m_engine_pipeline* pipeline);
int m_engine_create_texture_mvp_graphics_pipeline_descriptor_pool(m_engine_context* context, m_engine_pipeline* ui_pipeline);
int m_engine_create_texture_mvp_graphics_pipeline_descriptor_sets(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, m_engine_texture* texture);

//Builtin pipelines
//2D
int m_engine_create_2d_colour_texture_mvp_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers, m_engine_texture* texture);
int m_engine_create_2d_colour_mvp_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers);
int m_engine_create_2d_texture_mvp_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers, m_engine_texture* texture);
//3D
int m_engine_create_3d_colour_texture_mvp_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers, m_engine_texture* texture);
int m_engine_create_3d_colour_mvp_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers);

//Shaders
m_engine_shaders* m_engine_load_shaders(m_engine_context* context, char* vertex_shader_path, char* fragment_shader_path);
int m_engine_destroy_shaders(m_engine_context* context, m_engine_shaders** shaders);

//Dynamic state
int m_engine_set_dynamic_state(m_engine_context* context, VkCommandBuffer commandBuffer);

//Command buffers
VkCommandBuffer* m_engine_create_command_buffers(m_engine_context* context, uint32_t number_of_command_buffers, uint32_t command_buffer_type);
int m_engine_free_command_buffers(m_engine_context* context, uint32_t number_of_command_buffers, uint32_t command_buffer_type, VkCommandBuffer* command_buffers);

int m_engine_begin_command_buffer(VkCommandBuffer command_buffer);
int m_engine_end_command_buffer(VkCommandBuffer command_buffer);

int m_engine_end_and_submit_command_buffer(m_engine_context* context, uint32_t command_buffer_type, VkCommandBuffer command_buffer);

int m_engine_submit_command_buffers_graphics(m_engine_context* context, uint32_t command_buffer_count, VkCommandBuffer* command_buffers);
int m_engine_submit_command_buffers_graphics_transfer_operations(m_engine_context* context, uint32_t command_buffer_count, VkCommandBuffer* command_buffers);
int m_engine_submit_command_buffers_transfer(m_engine_context* context, uint32_t command_buffer_count, VkCommandBuffer* command_buffers);

//Vertex buffers
void m_engine_create_buffer(m_engine_context* context, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, m_engine_buffer* buffer_to_create);
int m_engine_destroy_buffer(m_engine_context* context, m_engine_buffer* buffer_to_destroy);

int m_engine_clear_buffer_waste(m_engine_context* context, m_engine_waste_buffer_container* waste);

int m_engine_create_cpu_visible_vertex_buffer(m_engine_context* context, m_engine_buffer* buffer, VkDeviceSize buffer_size, void* data, size_t data_size);
int m_engine_create_high_performance_vertex_buffer(m_engine_context* context, m_engine_buffer* buffer, VkDeviceSize buffer_size, void* data, size_t data_size, VkCommandBuffer command_buffer, m_engine_waste_buffer_container* waste_container);

void m_engine_copy_buffer(m_engine_context* context, VkCommandBuffer command_buffer, VkBuffer source_buffer, VkBuffer dst_buffer, VkDeviceSize size);
int m_engine_copy_into_high_performance_buffer(m_engine_context* context, m_engine_buffer* buffer, void* data, VkDeviceSize data_size, VkDeviceSize dst_offset, VkCommandBuffer command_buffer, m_engine_waste_buffer_container* waste_container);

int m_engine_release_transfer_ownership(m_engine_context* context, VkCommandBuffer command_buffer, m_engine_buffer* buffer);

//Camera
void m_engine_init_camera(m_engine_camera* camera, float x, float y, float z, float fov);
void m_engine_update_camera(m_engine_context* context, m_engine_camera* camera);
void m_engine_get_view_matrix_fron_camera(m_engine_camera* camera, mat4 dest);
void m_engine_get_proj_matrix_from_camera(m_engine_context* context, m_engine_camera* camera, mat4 dest);

//Textures
int m_engine_load_texture_from_file(m_engine_context* context, m_engine_texture* texture, uint8_t enable_linear_filtering, char* path, VkCommandBuffer command_buffer, uint32_t command_buffer_type);
int m_engine_create_texture_atlas(m_engine_context* context, m_engine_texture* output_texture, uint8_t enable_linear_filtering, VkCommandBuffer command_buffer, uint32_t command_buffer_type, uint32_t number_of_images, char* paths[number_of_images], vec2 texture_uvs[number_of_images][4]);
int m_engine_destroy_texture(m_engine_context* context, m_engine_texture* texture);