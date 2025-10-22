#include <iostream>
#include <string>
#include <sstream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "stb_image.h"

#include "Camera.h"
#include "utils.h"
#include "shaders/Shader.h"

namespace
{
    float last_x = 625, last_y = 450;
    bool first_mouse = true;

    float delta_time = 0.f, current_frame = 0.f, last_frame = 0.f;
    Camera camera(glm::vec3(8.f, 1.0f, 3.0f));

    void framebuffer_size_callback(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    void mouse_callback(GLFWwindow* window, double x_pos, double y_pos)
    {
        if (first_mouse)
        {
            last_x = x_pos;
            last_y = y_pos;
            first_mouse = false;
        }

        float x_offset = x_pos - last_x;
        float y_offset = last_y - y_pos;
        // inverted: value increases from bottom to top; negative values rotate counter-clockwise.
        last_x = x_pos;
        last_y = y_pos;

        camera.process_mouse_movement(x_offset, y_offset);
    }

    void scroll_callback(GLFWwindow* window, double x_offset, double y_offset)
    {
        camera.process_mouse_scroll(static_cast<float>(y_offset));
    }

    void process_input(GLFWwindow* window)
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera.process_keyboard(FORWARD, delta_time);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera.process_keyboard(BACKWARD, delta_time);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera.process_keyboard(LEFT, delta_time);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera.process_keyboard(RIGHT, delta_time);
    }

    glm::vec3 sphericalToCartesian(float pitch, float yaw)
    {
        float pitch_radians = glm::radians(pitch);
        float yaw_radians = glm::radians(yaw);

        float x = cos(pitch_radians) * cos(yaw_radians);
        float y = sin(pitch_radians);
        float z = cos(pitch_radians) * sin(yaw_radians);

        return {x, y, z};
    }
}

int main(int argc, char* argv[])
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1250, 900, "LearnOpenGL", nullptr, nullptr);

    if (!window)
    {
        std::cout << "Failed to create GLFW window" << '\n';
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << '\n';
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 1250, 900);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glEnable(GL_DEPTH_TEST);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    float vertices[] = {
        // positions          // normals           // texture coords
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,

        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,

        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f
    };

    glm::vec3 cube_positions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f),
        glm::vec3( 2.0f,  5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3( 2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f,  3.0f, -7.5f),
        glm::vec3( 1.3f, -2.0f, -2.5f),
        glm::vec3( 1.5f,  2.0f, -2.5f),
        glm::vec3( 1.5f,  0.2f, -1.5f),
        glm::vec3(-1.3f,  1.0f, -1.5f)
    };

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindVertexArray(vao);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    GLuint light_vao;
    glGenVertexArrays(1, &light_vao);
    glBindVertexArray(light_vao);

    // we only need to bind to the VBO, the container's VBO's data already contains the data.
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // set the vertex attribute 
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // load textures
    GLuint container_diffuse_map, container_specular_map, container_emissive_map;
    glGenTextures(1, &container_diffuse_map);
    glGenTextures(1, &container_specular_map);
    glGenTextures(1, &container_emissive_map);
    
    int img_width, img_height, img_channels;
    
    stbi_set_flip_vertically_on_load(true);
    
    unsigned char* container_diffuse_map_data = load_image("./container2.png", img_width, img_height, img_channels);
    
    if (container_diffuse_map_data)
    {
        glActiveTexture(GL_TEXTURE0);
        
        glBindTexture(GL_TEXTURE_2D, container_diffuse_map);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img_width, img_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, container_diffuse_map_data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        stbi_image_free(container_diffuse_map_data);
    }
    else
    {
        std::cout << "Failed to load container diffuse map" << '\n';
        stbi_image_free(container_diffuse_map_data);
    }

    unsigned char* container_specular_map_data = load_image("./container2_specular.png", img_width, img_height, img_channels);

    if (container_specular_map_data)
    {
        glActiveTexture(GL_TEXTURE1);
        
        glBindTexture(GL_TEXTURE_2D, container_specular_map);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img_width, img_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, container_specular_map_data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        stbi_image_free(container_specular_map_data);
    }
    else
    {
        std::cout << "Failed to load container specular map" << '\n';
        stbi_image_free(container_specular_map_data);
    }

    unsigned char* container_emissive_map_data = load_image("./matrix.jpg", img_width, img_height, img_channels);
    
    if (container_emissive_map_data)
    {
        glActiveTexture(GL_TEXTURE2);
        
        glBindTexture(GL_TEXTURE_2D, container_emissive_map);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img_width, img_height, 0, GL_RGB, GL_UNSIGNED_BYTE, container_emissive_map_data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        stbi_image_free(container_emissive_map_data);
    }
    else
    {
        std::cout << "Failed to load container emissive map" << '\n';
        stbi_image_free(container_emissive_map_data);
    }
    
    // set shader program uniforms
    glm::mat4 container_model{glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f))};
    /*
    float light_pitch = -5.f;
    float light_yaw = 90.f;
    float dist_from_center = 3.f;

    glm::vec3 light_position = sphericalToCartesian(light_pitch, light_yaw) * dist_from_center;

    std::vector<float> light_position_vec{light_position.x, light_position.y, light_position.z};
    glm::mat4 light_model{
        glm::scale(glm::translate(glm::mat4(1.0f), light_position), glm::vec3(0.2f))
    };
    */
    
    const Shader container_shader{"./shaders/container/vertex.glsl", "./shaders/container/fragment.glsl"};
    const Shader light_shader{"./shaders/light/vertex.glsl", "./shaders/light/fragment.glsl"};

    
    std::vector<float> point_light_positions[] = {
        { 0.7f,  0.2f,  2.0f },
        { 2.3f, -3.3f, -4.0f },
        {-4.0f,  2.0f, -12.0f },
        { 0.0f,  0.0f, -3.0f }
    };

    std::vector<float> point_lights_ambient = {0.2f, 0.2f, 0.2f};
    std::vector<float> point_lights_diffuse = {0.9f, 0.9f, 0.9f};
    std::vector<float> point_lights_specular = {1.0f, 1.0f, 1.0f};

    std::vector<float> directional_light_ambient = {0.05f, 0.05f, 0.05f};
    std::vector<float> directional_light_diffuse = {0.4f, 0.4f, 0.4f};
    std::vector<float> directional_light_specular = {0.5f, 0.5f, 0.5f};

    float lights_constant = 1.f;
    float lights_linear = 0.09f;
    float lights_quadratic = 0.032f;

    container_shader.use();
    
    for (int i = 0; i < 4; i++)
    {
        std::ostringstream oss;
        oss << "point_lights[" << i << "]";
        std::string uniform_name = oss.str();

        container_shader.set_vec3_f(uniform_name + ".position", point_light_positions[i]);
        
        container_shader.set_vec3_f(uniform_name + ".ambient", point_lights_ambient);
        container_shader.set_vec3_f(uniform_name + ".diffuse", point_lights_diffuse);
        container_shader.set_vec3_f(uniform_name + ".specular", point_lights_specular);

        // set constants for light attenuation of a point light effective up to 50 units
        container_shader.set_float(uniform_name + ".constant", lights_constant);
        container_shader.set_float(uniform_name + ".linear", lights_linear);
        container_shader.set_float(uniform_name + ".quadratic", lights_quadratic);
    }
    
    // spot light
    container_shader.set_vec3_f("spot_light.position", {camera.position.x, camera.position.y, camera.position.z});
    container_shader.set_vec3_f("spot_light.direction", {camera.front.x, camera.front.y, camera.front.z});
    container_shader.set_float("spot_light.cut_off", glm::cos(glm::radians(12.5f)));
    container_shader.set_float("spot_light.outer_cut_off", glm::cos(glm::radians(17.5f)));

    container_shader.set_vec3_f("spot_light.ambient", {0.2f, 0.2f, 0.2f});
    container_shader.set_vec3_f("spot_light.diffuse", {0.8f, 0.8f, 0.8f});
    container_shader.set_vec3_f("spot_light.specular", {1.0f, 1.0f, 1.0f});

    container_shader.set_float("spot_light.constant", 1.0f);
    container_shader.set_float("spot_light.linear", 0.09f);
    container_shader.set_float("spot_light.quadratic", 0.032f);

    container_shader.set_vec3_f("dir_light.direction", {-0.2f, -1.0f, -0.3f});
    container_shader.set_vec3_f("dir_light.ambient", directional_light_ambient);
    container_shader.set_vec3_f("dir_light.diffuse", directional_light_diffuse);
    container_shader.set_vec3_f("dir_light.specular", directional_light_specular);
    

    // 0 for texture unit 0 (GL_TEXTURE0, which is the texture unit to which the diffuse map is bound)
    container_shader.set_int("material.diffuse", 0);

    // 1 for texture unit 1 (GL_TEXTURE1, which is the texture unit to which the specular map is bound)
    container_shader.set_int("material.specular", 1);

    // 2 for texture unit 2 (GL_TEXTURE2, which is the texture unit to which the emissive map is bound)
    container_shader.set_int("material.emissive", 2);
    
    container_shader.set_float("material.shininess", 32.f);
    /*
    light_shader.use();
    light_shader.set_mat4("model", light_model);
    */
    
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        process_input(window);

        glm::mat4 projection = glm::perspective(glm::radians(camera.zoom), 1250.f / 900.f, 0.1f, 100.f);
        glm::mat4 view = glm::lookAt(glm::vec3(camera.position.x, camera.position.y, camera.position.z),
                                     camera.position + camera.front, glm::vec3(0.0f, 1.0f, 0.0f));
        /*
        // calculate new light position and set it on the light shader
        light_yaw = (light_yaw + 60.f * delta_time) >= 360.f ? 0.f : light_yaw + 60.f * delta_time;
        // light_pitch = (light_pitch + 80.f * delta_time) >= 360.f ? 0.f : light_pitch + 80.f * delta_time;

        light_position = sphericalToCartesian(light_pitch, light_yaw) * dist_from_center;
        glm::vec3 light_position = sphericalToCartesian(light_pitch, light_yaw) * dist_from_center;
        light_position_vec = {light_position.x, light_position.y, light_position.z};

        light_model = glm::scale(glm::translate(glm::mat4(1.0f), light_position), glm::vec3(0.2f));
        light_shader.set_mat4("model", light_model);
        */
        
        container_shader.use();
        container_shader.set_mat4("projection", projection);
        container_shader.set_mat4("view", view);
        container_shader.set_vec3_f("view_position", {camera.position.x, camera.position.y, camera.position.z});
        
        container_shader.set_vec3_f("spot_light.position", {camera.position.x, camera.position.y, camera.position.z});
        container_shader.set_vec3_f("spot_light.direction", {camera.front.x, camera.front.y, camera.front.z});
        
        glBindVertexArray(vao);

        for(unsigned int i = 0; i < 10; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cube_positions[i]);
            // float angle = 20.0f * i;
            // model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            container_shader.set_mat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glBindVertexArray(light_vao);
        
        light_shader.use();
        light_shader.set_mat4("projection", projection);
        light_shader.set_mat4("view", view);
        light_shader.set_vec3_f("light_color", {1.0f, 1.0f, 1.0f});

        for (unsigned int i = 0; i < 4; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(point_light_positions[i][0], point_light_positions[i][1], point_light_positions[i][2]));
            model = glm::scale(model, glm::vec3(0.2f));
            light_shader.set_mat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        
        glfwSwapBuffers(window);
        glfwPollEvents();

        current_frame = static_cast<float>(glfwGetTime());
        delta_time = current_frame - last_frame;
        last_frame = current_frame;
    }

    glfwTerminate();
    return 0;
}
