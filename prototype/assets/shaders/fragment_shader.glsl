#version 330 core

in vec3 Normal;
in vec3 FragPos;
in vec3 LocalPos;

uniform vec3 u_Color;
uniform vec3 u_LightPos;
uniform sampler2D u_Texture;
uniform float u_TexScale;

out vec4 FragColor;

const vec3 lightColor = vec3(1.0f, 1.0f, 1.0f);
const vec3 ambientColor = vec3(0.8f, 0.8f, 0.8f) * 0.6f;

vec3 sampleTriPlanar(sampler2D tex, vec3 position, vec3 normal)
{
    vec3 blend = pow(abs(normal), vec3(4.0));
    blend /= max(blend.x + blend.y + blend.z, 0.0001);

    vec2 uvX = pos.yz * u_TexScale;
    vec2 uvY = pos.xz * u_TexScale;
    vec2 uvZ = pos.xy * u_TexScale;

    vec3 tx = texture(tex, uvX);
    vec3 ty = texture(tex, uvY);
    vec3 tz = texture(tex, uvZ);

    return tx * blend.x + ty * blend.y + tz * blend.z;
}
 
void main()
{
    vec3 normals = normalize(Normal);
    vec3 lightDir = normalize(u_LightPos - FragPos);

    float diffuse = max(dot(normals, lightDir), 0.0f);
    vec3 diff = diffuse * lightColor;

    vec3 texColor = sampleTriPlanar(u_Texture, LocalPos + vec(0.5), normals);

    FragColor = vec4((ambientColor + diffuse) * u_Color, 1.0);
}