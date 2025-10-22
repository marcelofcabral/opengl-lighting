#version 330 core

struct Material
{
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emissive;
    float shininess;
};

struct PointLight
{
    vec3 position;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

#define NUM_POINT_LIGHTS 4

struct SpotLight
{
    vec3 position;
    vec3 direction;
    float cut_off;
    float outer_cut_off; 

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

struct DirectionalLight
{
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform Material material;
uniform PointLight point_lights[NUM_POINT_LIGHTS];
uniform SpotLight spot_light;
uniform DirectionalLight dir_light;

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

uniform vec3 view_position;

out vec4 frag_color;

vec3 calculate_directional_light(DirectionalLight dir_light, vec3 normal, vec3 view_direction);
vec3 calculate_point_light(PointLight point_light, vec3 normal, vec3 frag_pos, vec3 view_direction);
vec3 calculate_spot_light(SpotLight spot_light, vec3 normal, vec3 frag_pos, vec3 view_direction);

vec3 calculate_diffuse_light(vec3 normal, vec3 light_direction, vec3 diffuse_color);
vec3 calculate_specular_light(vec3 normal, vec3 light_direction, vec3 view_direction, vec3 specular_color);
vec3 calculate_ambient_light(vec3 ambient_color);

float calculate_attenuation(vec3 light_position, float constant, float linear, float quadratic);

void main()
{
    vec3 normalized = normalize(normal);
    vec3 view_direction = normalize(view_position - frag_pos);

    vec3 result = calculate_directional_light(dir_light, normalized, view_direction);

    for (int i = 0; i < NUM_POINT_LIGHTS; i++)
    {
        result += calculate_point_light(point_lights[i], normalized, frag_pos, view_direction);
    }

    result += calculate_spot_light(spot_light, normalized, frag_pos, view_direction);
    
    frag_color = vec4(result, 1.0);
}

/*
    Directional, point and spot light calculations.    
*/

vec3 calculate_directional_light(DirectionalLight dir_light, vec3 normal, vec3 view_direction)
{
    vec3 light_direction = normalize(-dir_light.direction);

    vec3 ambient_reflected_light = calculate_ambient_light(dir_light.ambient);
    vec3 diffuse_reflected_light = calculate_diffuse_light(normal, light_direction, dir_light.diffuse);
    vec3 specular_reflected_light = calculate_specular_light(normal, light_direction, view_direction, dir_light.specular);

    return (ambient_reflected_light + diffuse_reflected_light + specular_reflected_light);
}

vec3 calculate_point_light(PointLight point_light, vec3 normal, vec3 frag_pos, vec3 view_direction)
{
    vec3 point_light_direction = normalize(point_light.position - frag_pos);

    vec3 ambient_reflected_light = calculate_ambient_light(point_light.ambient);
    vec3 diffuse_reflected_light = calculate_diffuse_light(normal, point_light_direction, point_light.diffuse);
    vec3 specular_reflected_light = calculate_specular_light(normal, point_light_direction, view_direction, point_light.specular);

    float attenuation = calculate_attenuation(point_light.position, point_light.constant, point_light.linear, point_light.quadratic);

    return (ambient_reflected_light + diffuse_reflected_light + specular_reflected_light) * attenuation;
}

vec3 calculate_spot_light(SpotLight spot_light, vec3 normal, vec3 frag_pos, vec3 view_direction)
{
    vec3 spot_light_direction = normalize(spot_light.position - frag_pos);

    float theta = dot(spot_light_direction, normalize(-spot_light.direction));
    float epsilon = spot_light.cut_off - spot_light.outer_cut_off;
    float intensity = clamp((theta - spot_light.outer_cut_off) / epsilon, 0.0, 1.0);
    
    vec3 ambient_reflected_light = calculate_ambient_light(spot_light.ambient);
    vec3 diffuse_reflected_light = calculate_diffuse_light(normal, spot_light_direction, spot_light.diffuse);
    vec3 specular_reflected_light = calculate_specular_light(normal, spot_light_direction, view_direction, spot_light.specular);

    float attenuation = calculate_attenuation(spot_light.position, spot_light.constant, spot_light.linear, spot_light.quadratic);

    return (ambient_reflected_light + diffuse_reflected_light + specular_reflected_light) * attenuation * intensity;
}

/*
    Diffuse, specular, ambient and attenuation calculations (shared across all the light types (mostly))    
*/

vec3 calculate_diffuse_light(vec3 normal, vec3 light_direction, vec3 diffuse_color)
{
    float diff_scale = max(dot(normal, light_direction), 0.0);

    return diff_scale * vec3(texture(material.diffuse, tex_coords)) * diffuse_color;
}

vec3 calculate_specular_light(vec3 normal, vec3 light_direction, vec3 view_direction, vec3 specular_color)
{
    vec3 reflection_direction = reflect(-light_direction, normal);
    float specular_component = pow(max(dot(view_direction, reflection_direction), 0.0), material.shininess);

    return specular_component * specular_color * vec3(texture(material.specular, tex_coords));
}

vec3 calculate_ambient_light(vec3 ambient_color)
{
    return vec3(texture(material.diffuse, tex_coords)) * ambient_color;
}

float calculate_attenuation(vec3 light_position, float constant, float linear, float quadratic)
{
    float distance = length(spot_light.position - frag_pos);

    return 1.0 / (spot_light.constant + spot_light.linear * distance + spot_light.quadratic * (distance * distance));
}