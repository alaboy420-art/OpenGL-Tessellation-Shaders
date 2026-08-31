#version 430 core

layout(isolines) in;

void main()
{
    float t = gl_TessCoord.x;

    // Recorremos los 6 bordes del hexágono
    int edgeCount = 6;
    int edge = int(gl_TessCoord.y * edgeCount);

    vec3 p0 = gl_in[edge].gl_Position.xyz;
    vec3 p1 = gl_in[(edge + 1) % edgeCount].gl_Position.xyz;

    vec3 p = mix(p0, p1, t);

    gl_Position = vec4(p, 1.0);
}
