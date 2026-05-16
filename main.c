#include "./m_engine/m_engine_backend.h"


#define SQUARE_UNOPENED_BIT 0b01000000
#define MINE_BIT 0b10000000
#define FLAG_BIT 0b00100000

#include <time.h>


#define square uint8_t

typedef struct {
    uint32_t x_size, y_size;
} board;

typedef struct {
    uint32_t texture_id;
    vec2 uv;
    vec2 pos;
} vertex;

#define BOARD_LOOP(board) for(int x = 0; x < board.x_size; ++x){for(int y = 0; y < board.y_size; ++y){

#define GET(board, squares, x, y) return squares[x][y]
#define SET(board, squares, x, y, value) squares[x][y] = value
#define OR(board, squares, x, y, value) squares[x][y] |= value

#define NUM_TEXTURES 13


void load_textures(m_engine_context* context, m_engine_texture* textures, VkCommandBuffer command_buffer){
    m_engine_load_texture_from_file(context, &textures[0], 0, "./textures/zero.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[1], 0, "./textures/one.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[2], 0, "./textures/two.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[3], 0, "./textures/three.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[4], 0, "./textures/four.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[5], 0, "./textures/five.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[6], 0, "./textures/six.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[7], 0, "./textures/seven.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[8], 0, "./textures/eight.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[9], 0, "./textures/flag.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[10], 0, "./textures/mine.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[11], 0, "./textures/unopened.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
    m_engine_load_texture_from_file(context, &textures[12], 0, "./textures/trophy.png", command_buffer, M_ENGINE_COMMAND_BUFFER_GRAPHICS);
}


void create_graphics_pipeline(m_engine_context* context, m_engine_pipeline* pipeline, m_engine_buffer* uniform_buffers, void** mapped_uniform_buffers, m_engine_texture* textures){

    m_engine_get_graphics_pipeline_base(context, pipeline);


    for(int i = 0; i < context->max_frames_in_flight; ++i){
        m_engine_create_buffer(context, sizeof(m_engine_pipeline_uniform), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, &uniform_buffers[i]);
        vkMapMemory(context->device, uniform_buffers[i].buffer_memory, 0, uniform_buffers->size, 0, &mapped_uniform_buffers[i]);
    }

    m_engine_shaders* shaders = m_engine_load_shaders(context, "./shaders/vert.spv", "./shaders/frag.spv");



    //Configure vertex binding
    VkVertexInputBindingDescription ui_vertex_input_binding_desc = {};
    ui_vertex_input_binding_desc.binding = 0;
    ui_vertex_input_binding_desc.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    ui_vertex_input_binding_desc.stride = sizeof(vertex);

    
    
    //Configure binding descriptions
    VkVertexInputAttributeDescription binding_desc[3];
    
    //Position
    binding_desc[0].binding = 0;
    binding_desc[0].location = 0;
    binding_desc[0].format = VK_FORMAT_R32_UINT;
    binding_desc[0].offset = offsetof(vertex, texture_id);
    
    //Colour
    binding_desc[1].binding = 0;
    binding_desc[1].location = 1;
    binding_desc[1].format = VK_FORMAT_R32G32_SFLOAT;
    binding_desc[1].offset = offsetof(vertex, uv);
    
    //Texture coord
    binding_desc[2].binding = 0;
    binding_desc[2].location = 2;
    binding_desc[2].format = VK_FORMAT_R32G32_SFLOAT;
    binding_desc[2].offset = offsetof(vertex, pos);

    //Put info into pipeline
    pipeline->vertex_input_create_info.vertexBindingDescriptionCount = 1;
    pipeline->vertex_input_create_info.pVertexBindingDescriptions = &ui_vertex_input_binding_desc;

    pipeline->vertex_input_create_info.vertexAttributeDescriptionCount = 3;
    pipeline->vertex_input_create_info.pVertexAttributeDescriptions = binding_desc;


    //Descriptor set layout
    #define DESCRIPTOR_SET_LAYOUT_COUNT 2
    

    VkDescriptorSetLayoutBinding bindings[DESCRIPTOR_SET_LAYOUT_COUNT];

   //Uniform buffer
    bindings[0].binding = 0;
    bindings[0].descriptorCount = 1;
    bindings[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    bindings[0].stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    bindings[0].pImmutableSamplers = NULL;

    //Texture sampler
    bindings[1].binding = 1;
    bindings[1].descriptorCount = NUM_TEXTURES;
    bindings[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    bindings[1].pImmutableSamplers = NULL;
    bindings[1].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;


    VkDescriptorSetLayoutCreateInfo layout_create_info = {};
    layout_create_info.bindingCount = DESCRIPTOR_SET_LAYOUT_COUNT;
    layout_create_info.pBindings = bindings;
    layout_create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;

    if(vkCreateDescriptorSetLayout(context->device, &layout_create_info, NULL, &pipeline->descriptor_set_layout) != VK_SUCCESS){
        printf("Failed to create descriptor set layout in create_graphics_pipeline", 40);
    }
    pipeline->pipeline_layout_create_info.setLayoutCount = 1;
    pipeline->pipeline_layout_create_info.pSetLayouts = &pipeline->descriptor_set_layout;



    //Descriptor pool
    #define PIPELINE_DESCRIPTOR_POOL_SIZE_COUNT 2

    VkDescriptorPoolSize pool_size[PIPELINE_DESCRIPTOR_POOL_SIZE_COUNT] = {};

    pool_size[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    pool_size[0].descriptorCount = context->max_frames_in_flight;

    pool_size[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    pool_size[1].descriptorCount = context->max_frames_in_flight * NUM_TEXTURES;



    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.poolSizeCount = PIPELINE_DESCRIPTOR_POOL_SIZE_COUNT;
    pool_info.pPoolSizes = pool_size;

    pool_info.maxSets = context->max_frames_in_flight;
    pool_info.flags = 0;

    if(vkCreateDescriptorPool(context->device, &pool_info, NULL, &pipeline->descriptor_pool) != VK_SUCCESS){
        printf("Failed to create descriptor pool for chunk pipeline (not a m_engine function)");
        quick_exit(1);
    }



    //Allocate descriptor set array
    pipeline->descriptor_sets = calloc(context->max_frames_in_flight, sizeof(VkDescriptorSet));

    //vulkan expects an array of descriptor set layouts, so we must create one and fill it in
    VkDescriptorSetLayout temp_layouts[context->max_frames_in_flight];
    for(int i = 0; i < context->max_frames_in_flight; ++i){
        temp_layouts[i] = pipeline->descriptor_set_layout;
    }

    VkDescriptorSetAllocateInfo allocate_info = {};
    allocate_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocate_info.descriptorPool = pipeline->descriptor_pool;
    allocate_info.descriptorSetCount = context->max_frames_in_flight;
    allocate_info.pSetLayouts = temp_layouts;
    
    if(vkAllocateDescriptorSets(context->device, &allocate_info, pipeline->descriptor_sets) != VK_SUCCESS){
        printf("Failed to create chunk pipeline descriptor sets (not an m_engine function)");
        quick_exit(1);
    }






    for(int i = 0; i < context->max_frames_in_flight; ++i){
        
        //Uniform buffer
        VkDescriptorBufferInfo buffer_info = {};
        buffer_info.buffer = uniform_buffers[i].buffer;
        buffer_info.offset = 0;
        buffer_info.range = sizeof(m_engine_pipeline_uniform);
        
        VkDescriptorImageInfo image_infos[NUM_TEXTURES] = {};

        //Combined image sampler
        for(int i = 0; i < NUM_TEXTURES; ++i){
            image_infos[i].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            image_infos[i].imageView = textures[i].texture_image_view;
            image_infos[i].sampler = textures[i].texture_sampler;
        }


        VkWriteDescriptorSet descriptor_writes[DESCRIPTOR_SET_LAYOUT_COUNT] = {};

        //Uniform buffer
        descriptor_writes[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptor_writes[0].dstSet = pipeline->descriptor_sets[i];
        descriptor_writes[0].dstBinding = 0;
        descriptor_writes[0].dstArrayElement = 0;
        descriptor_writes[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptor_writes[0].descriptorCount = 1;
        descriptor_writes[0].pBufferInfo = &buffer_info;

        //Combined image sampler
        descriptor_writes[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptor_writes[1].dstSet = pipeline->descriptor_sets[i];
        descriptor_writes[1].dstBinding = 1;
        descriptor_writes[1].dstArrayElement = 0;
        descriptor_writes[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        descriptor_writes[1].descriptorCount = NUM_TEXTURES;
        descriptor_writes[1].pImageInfo = image_infos;


        vkUpdateDescriptorSets(context->device, DESCRIPTOR_SET_LAYOUT_COUNT, descriptor_writes, 0, NULL);
    }






    m_engine_create_graphics_pipeline(context, pipeline, shaders);

    m_engine_destroy_shaders(context, &shaders);

}


uint8_t tex_id_from_square(square sq){
    if(sq & FLAG_BIT){
        return 9;
    } else if(sq & SQUARE_UNOPENED_BIT){
        return 11;
    } else if(sq & MINE_BIT){
        return 10;
    } else if(sq == 9){
        return 12;
    }
    
    return sq & 0b00001111;
}


void mesh_square(board* b, vertex* vertices, square sq, float x, float y, float horizontal_ratio, float vertical_ratio){

    int vertex_index = ((y * b->x_size) + x) * 6;

    vertices[vertex_index].texture_id = tex_id_from_square(sq);
    vertices[vertex_index + 1].texture_id = tex_id_from_square(sq);
    vertices[vertex_index + 2].texture_id = tex_id_from_square(sq);
    vertices[vertex_index + 3].texture_id = tex_id_from_square(sq);
    vertices[vertex_index + 4].texture_id = tex_id_from_square(sq);
    vertices[vertex_index + 5].texture_id = tex_id_from_square(sq);

    // printf("bx %u by %u\n", b->x_size, b->y_size);


    //tri 1
    vertices[vertex_index].pos[0] = x / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index].pos[1] = (y + 1) / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index].uv[0] = 0;
    vertices[vertex_index].uv[1] = 1;

    vertices[vertex_index + 1].pos[0] = (x + 1) / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index + 1].pos[1] = (y + 1) / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index + 1].uv[0] = 1;
    vertices[vertex_index + 1].uv[1] = 1;

    vertices[vertex_index + 2].pos[0] = x / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index + 2].pos[1] = y / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index + 2].uv[0] = 0;
    vertices[vertex_index + 2].uv[1] = 0;

    //tri 2
    vertices[vertex_index + 3].pos[0] = x / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index + 3].pos[1] = y / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index + 3].uv[0] = 0;
    vertices[vertex_index + 3].uv[1] = 0;

    vertices[vertex_index + 4].pos[0] = (x + 1) / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index + 4].pos[1] = y / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index + 4].uv[0] = 1;
    vertices[vertex_index + 4].uv[1] = 0;

    vertices[vertex_index + 5].pos[0] = (x + 1) / ((float)b->x_size / (2 * horizontal_ratio)) - horizontal_ratio;
    vertices[vertex_index + 5].pos[1] = (y + 1) / ((float)b->y_size / (2 * vertical_ratio)) - vertical_ratio;
    vertices[vertex_index + 5].uv[0] = 1;
    vertices[vertex_index + 5].uv[1] = 1;
    

    
    
}


vertex* mesh_board(board* board_to_mesh, square squares[board_to_mesh->x_size][board_to_mesh->y_size], uint32_t* num_vertices, uint32_t screen_x, uint32_t screen_y){

    vertex* verts = calloc(board_to_mesh->x_size * board_to_mesh->y_size * 6, sizeof(vertex));
    *num_vertices = board_to_mesh->x_size * board_to_mesh->y_size * 6;


    float horizontal_ratio = (float)screen_y / (float)screen_x; //how much screen width we should use
    float vertical_ratio = (float)screen_x / (float)screen_y; //same but for vertical

    if(horizontal_ratio > 1){
        horizontal_ratio = 1;
    }
    if(vertical_ratio > 1){
        vertical_ratio = 1;
    }
    
    
    BOARD_LOOP((*board_to_mesh))
        mesh_square(board_to_mesh, verts, squares[x][y], (float)x, (float)y, horizontal_ratio, vertical_ratio);
    }}

    return verts;

    
}

int num_mines_surroudning(board* board, square squares[board->x_size][board->y_size], int x, int y){
    int num_mines = 0;

    //Top row
    if(x - 1 >= 0 && y + 1 < board->y_size){
        if(squares[x - 1][y + 1] & MINE_BIT){
            ++num_mines;
        }
    }
    if(y + 1 < board->y_size){
        if(squares[x][y + 1] & MINE_BIT){
            ++num_mines;
        }
    }
    if(x + 1 < board->x_size && y + 1 < board->y_size){
        if(squares[x + 1][y + 1] & MINE_BIT){
            ++num_mines;
        }
    }


    //Left
    if(x - 1 >= 0){
        if(squares[x - 1][y] & MINE_BIT){
            ++num_mines;
        }
    }

    //Right
    if(x + 1 < board->x_size){
        if(squares[x + 1][y] & MINE_BIT){
            ++num_mines;
        }
    }

    //Bottom row
    if(x - 1 >= 0 && y - 1 >= 0){
        if(squares[x - 1][y - 1] & MINE_BIT){
            ++num_mines;
        }
    }
    if(y - 1 >= 0){
        if(squares[x][y - 1] & MINE_BIT){
            ++num_mines;
        }
    }
    if(x + 1 < board->x_size && y - 1 >= 0){
        if(squares[x + 1][y - 1] & MINE_BIT){
            ++num_mines;
        }
    }

    return num_mines;

}



void spread_zero(board* board, square squares[board->x_size][board->y_size], int x, int y){

    // printf("spreading zeros\n");

    //Top row
    if(x - 1 >= 0 && y + 1 < board->y_size){
        if((squares[x - 1][y + 1] & 0b1111) == 0){
            if(squares[x - 1][y + 1] & SQUARE_UNOPENED_BIT){
                squares[x - 1][y + 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x - 1, y + 1);
            }
        } else {
            squares[x - 1][y + 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }
    if(y + 1 < board->y_size){
        if((squares[x][y + 1] & 0b1111) == 0){
            if(squares[x][y + 1] & SQUARE_UNOPENED_BIT){
                squares[x][y + 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x, y + 1);
            }
        } else {
            squares[x][y + 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }
    if(x + 1 < board->x_size && y + 1 < board->y_size){
        if((squares[x + 1][y + 1] & 0b1111) == 0){
            if(squares[x + 1][y + 1] & SQUARE_UNOPENED_BIT){
                squares[x + 1][y + 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x + 1, y + 1);
            }
        } else {
            squares[x + 1][y + 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }


    //Left
    if(x - 1 >= 0){
        if((squares[x - 1][y] & 0b1111) == 0){
            if(squares[x - 1][y] & SQUARE_UNOPENED_BIT){
                squares[x - 1][y] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x - 1, y);
            }
        } else {
            squares[x - 1][y] &= (~SQUARE_UNOPENED_BIT);
        }
    }

    //Right
    if(x + 1 < board->x_size){
        if((squares[x + 1][y] & 0b1111) == 0){
            if(squares[x + 1][y] & SQUARE_UNOPENED_BIT){
                squares[x + 1][y] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x + 1, y);
            }
        } else {
            squares[x + 1][y] &= (~SQUARE_UNOPENED_BIT);
        }
    }

    //Bottom row
    if(x - 1 >= 0 && y - 1 >= 0){
        if((squares[x - 1][y - 1] & 0b1111) == 0){
            if(squares[x - 1][y - 1] & SQUARE_UNOPENED_BIT){
                squares[x - 1][y - 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x - 1, y - 1);
            }
        } else {
            squares[x - 1][y - 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }
    if(y - 1 >= 0){
        if((squares[x][y - 1] & 0b1111) == 0){
            if(squares[x][y - 1] & SQUARE_UNOPENED_BIT){
                squares[x][y - 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x, y - 1);
            }
        } else {
            squares[x][y - 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }
    if(x + 1 < board->x_size && y - 1 >= 0){
        if((squares[x + 1][y - 1] & 0b1111) == 0){
            if(squares[x + 1][y - 1] & SQUARE_UNOPENED_BIT){
                squares[x + 1][y - 1] &= (~SQUARE_UNOPENED_BIT);
                spread_zero(board, squares, x + 1, y - 1);
            }
        } else {
            squares[x + 1][y - 1] &= (~SQUARE_UNOPENED_BIT);
        }
    }

}

void generate_board(board* board, square squares[board->x_size][board->y_size], int mouse_x, int mouse_y){


    srand(time(0));

    //Place mines
    BOARD_LOOP((*board))
        if(abs(x - mouse_x) + abs(y - mouse_y) > 3){ //ensures the square the mouse is on and a few around it arent mines
            if((float)rand() / RAND_MAX > 0.8){
                squares[x][y] |= MINE_BIT;
            }
        }
    }}

    BOARD_LOOP((*board))
        squares[x][y] |= num_mines_surroudning(board, squares, x, y);
    }}

}



int detect_win(board* board, square squares[board->x_size][board->y_size]){
    
    BOARD_LOOP((*board))
        if((squares[x][y] & 0b1111)){

            if(squares[x][y] & SQUARE_UNOPENED_BIT && !(squares[x][y] & MINE_BIT)){
                // printf("TILE %d %d is %u!\n", x, y, squares[x][y]);
                return 0;
            }
        }
    }}

    return 1;

}



int main(){
    printf("hello world\n");

    
    //Create the board
    board game_board = {};
    game_board.x_size = 50;
    game_board.y_size = 50;

    printf("Board size?: ");
    scanf("%u", &game_board.x_size);
    game_board.y_size = game_board.x_size;
    printf("Size: %u\n", game_board.x_size);

    square (*squares)[game_board.y_size] = calloc(1, sizeof(square[game_board.x_size][game_board.y_size]));
    
    m_engine_context context = {};
    context.window_name = "Minesweeper";
    context.target_x_resolution = 1000;
    context.target_y_resolution = 1000;
    context.max_frames_in_flight = 2;
    m_engine_context_create(&context);
    m_engine_set_window_icon(&context, "./textures/eight.png");


    VkCommandBuffer* command_buffers = m_engine_create_command_buffers(&context, context.max_frames_in_flight, M_ENGINE_COMMAND_BUFFER_GRAPHICS);

    m_engine_texture textures[NUM_TEXTURES] = {};
    load_textures(&context, textures, command_buffers[0]);

    m_engine_pipeline pipeline = {};
    
    
    //Create uniform buffers
    m_engine_buffer uniform_buffers[context.max_frames_in_flight] = {};
    void* mapped_uniform_buffers[context.max_frames_in_flight] = {};

    create_graphics_pipeline(&context, &pipeline, uniform_buffers, mapped_uniform_buffers, textures);

    m_engine_buffer test_buffer = {};
    uint32_t num_vertices;



    // printf("about\n");
    m_engine_create_cpu_visible_vertex_buffer(&context, &test_buffer, game_board.x_size * game_board.y_size * 6 * sizeof(vertex), NULL, 0);
    // printf("done\n");
    
    
    //Label for restarting the game
    restart:

    float start_time = glfwGetTime();
    
    BOARD_LOOP(game_board)
        squares[x][y] = SQUARE_UNOPENED_BIT;
    }}




    vertex* test_v = mesh_board(&game_board, squares, &num_vertices, context.swapchain_image_extent.width, context.swapchain_image_extent.height);



    void* mapped_memory;
    vkMapMemory(context.device, test_buffer.buffer_memory, 0, sizeof(vertex) * num_vertices, 0, &mapped_memory);
    memcpy(mapped_memory, test_v, sizeof(vertex) * num_vertices);
    vkUnmapMemory(context.device, test_buffer.buffer_memory);


    free(test_v);

    uint8_t first_click = 1;
    uint8_t game_over = 0;
    uint8_t force_board_update = 0;
    
    
    while(m_engine_update_context(&context)){

        if(game_over && (glfwGetKey(context.window, GLFW_KEY_ENTER) == GLFW_PRESS)){
            goto restart;
        }

        if(detect_win(&game_board, squares) && !first_click && !game_over){
            game_over = 1;
            BOARD_LOOP(game_board)
                squares[x][y] = 9;
            }}
            force_board_update = 1;
            printf("Time: %f\n", glfwGetTime() - start_time);
        }

        //GAME LOGIC


        float horizontal_ratio = (float)context.swapchain_image_extent.height / (float)context.swapchain_image_extent.width; //how much screen width we should use
        float vertical_ratio = (float)context.swapchain_image_extent.width / (float)context.swapchain_image_extent.height; //same but for vertical

        if(horizontal_ratio > 1){
            horizontal_ratio = 1;
        }
        if(vertical_ratio > 1){
            vertical_ratio = 1;
        }
        
        float mx = context.mouse_x_pos / (context.swapchain_image_extent.width / 2) - 1;
        float my = context.mouse_y_pos / (context.swapchain_image_extent.height / 2) - 1;

        

        // printf("mx %f my %f\n", mx, my);

        int square_x = (((mx / horizontal_ratio) + 1) / 2) * game_board.x_size;
        int square_y = (((my / vertical_ratio) + 1) / 2) * game_board.y_size;

        // printf("sqx %u sqy %u\n", square_x, square_y);

        if(context.has_framebuffer_been_resized && context.internal_framebuffer_resize == 0){ //we need to wait for internal resize to be 0 so that the swapchain resolution has been updated
            force_board_update = 1; //resize board when screen size changes
            context.has_framebuffer_been_resized = 0;
        }


        if(context.mouse_button_1 && !context.old_mouse_button_1 && (!(squares[square_x][square_y] & FLAG_BIT))){ //reveal square if clicked

            if(first_click){ //Generate board on first click, we generate on first click to make sure the first tile and surrounding ones are zeros
                first_click = 0;
                generate_board(&game_board, squares, square_x, square_y);
            }

            squares[square_x][square_y] &= (~SQUARE_UNOPENED_BIT); //reveal square
            if(squares[square_x][square_y] & MINE_BIT){ //you just lost the game

                game_over = 1;

                //Reveal all squares if a mine is clicked
                BOARD_LOOP(game_board)
                    squares[x][y] &= (~SQUARE_UNOPENED_BIT);
                }}
                

            } else if((squares[square_x][square_y] & 0b1111) == 0){ //if the tile is zero, recursivly go thru all other surrounding zeros and open them ("unlocking new areas")
                // printf("ITS ZERO\n");
                spread_zero(&game_board, squares, square_x, square_y);
            }
        }

        if(context.mouse_button_2 && !context.old_mouse_button_2){ //if flagging/unflagging
            if(squares[square_x][square_y] & FLAG_BIT){ //remove flag if already present
                squares[square_x][square_y] &= (~FLAG_BIT);
            } else if(squares[square_x][square_y] & SQUARE_UNOPENED_BIT) {
                squares[square_x][square_y] |= FLAG_BIT; //add flag otherwise
            }

            

        }


        if((context.mouse_button_2 && !context.old_mouse_button_2) || (context.mouse_button_1 && !context.old_mouse_button_1 && (!(squares[square_x][square_y] & FLAG_BIT))) || force_board_update){ //mesh board if needed
            
            if(force_board_update){
                force_board_update = 0;
            }

            vertex* v = mesh_board(&game_board, squares, &num_vertices, context.swapchain_image_extent.width, context.swapchain_image_extent.height);
            void* mapped_memory;
            vkMapMemory(context.device, test_buffer.buffer_memory, 0, sizeof(vertex) * num_vertices, 0, &mapped_memory);
            memcpy(mapped_memory, v, sizeof(vertex) * num_vertices);
            vkUnmapMemory(context.device, test_buffer.buffer_memory);
            free(v);
        }



        m_engine_start_rendering(&context, command_buffers[context.current_frame_in_flight]);
        m_engine_begin_command_buffer(command_buffers[context.current_frame_in_flight]);
        m_engine_start_render_pass(&context, command_buffers[context.current_frame_in_flight]);
        m_engine_bind_graphics_pipeline(&context, command_buffers[context.current_frame_in_flight], &pipeline);
        m_engine_set_dynamic_state(&context, command_buffers[context.current_frame_in_flight]);


        m_engine_pipeline_uniform uniform = {};
        glm_mat4_identity(uniform.model);
        glm_mat4_identity(uniform.view);
        glm_mat4_identity(uniform.projection);

        memcpy(mapped_uniform_buffers[context.current_frame_in_flight], &uniform, sizeof(m_engine_pipeline_uniform));

        // //Actual drawing code
        vkCmdBindDescriptorSets(command_buffers[context.current_frame_in_flight], VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.pipeline_layout, 0, 1, &pipeline.descriptor_sets[context.current_frame_in_flight], 0, NULL);

        //DRAW HERE

        VkDeviceSize temp_offset = 0;

        vkCmdBindVertexBuffers(command_buffers[context.current_frame_in_flight], 0, 1, &test_buffer.buffer, &temp_offset);

        vkCmdDraw(command_buffers[context.current_frame_in_flight], num_vertices, 1, 0, 0);



        m_engine_end_render_pass(&context, command_buffers[context.current_frame_in_flight]);

        // m_engine_end_command_buffer(graphics_command_buffers[context->current_frame_in_flight]);
        m_engine_end_command_buffer(command_buffers[context.current_frame_in_flight]);
        m_engine_submit_command_buffers_graphics(&context, 1, &command_buffers[context.current_frame_in_flight]);

        m_engine_present_graphics(&context);
        m_engine_update_current_frame_in_flight(&context);
        
    }


    //Cleanup
    
    vkDeviceWaitIdle(context.device);
    free(squares);

    for(int i = 0; i < NUM_TEXTURES; ++i){
        m_engine_destroy_texture(&context, &textures[i]);
    }

    for(int i = 0; i < context.max_frames_in_flight; ++i){
        m_engine_destroy_buffer(&context, &uniform_buffers[i]);
    }

    m_engine_destroy_pipeline(&context, &pipeline);
    m_engine_destroy_buffer(&context, &test_buffer);

    

    m_engine_context_destroy(&context);
    return 0;
}