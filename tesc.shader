#version 430 core

layout(vertices = 6) out;

void main()
{
    // Pasar posiciones directamente
    gl_out[gl_InvocationID].gl_Position =
        gl_in[gl_InvocationID].gl_Position;

    // Solo el hilo 0 define los niveles
    if (gl_InvocationID == 0)
    {
        // Isolines SOLO permite 2 niveles
        gl_TessLevelOuter[0] = 6.0;   // cuántas líneas alrededor
        gl_TessLevelOuter[1] = 6.0;   // cuántas divisiones radiales

        gl_TessLevelInner[0] = 1.0;   // centro
    }
}
