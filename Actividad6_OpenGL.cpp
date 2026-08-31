#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#include <glad/glad.h>    
#include <GLFW/glfw3.h>   
#pragma comment (lib, "opengl32.lib")

// Cargar fuente de shader desde el archivo
std::string loadShaderSource(const char* filepath)
{
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir shader: " << filepath << "\n";
        return std::string();
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint compileShader(const char* filepath, GLenum type)
{
    std::string src = loadShaderSource(filepath);
    if (src.empty()) return 0;

    const char* c_src = src.c_str();
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &c_src, NULL);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);
        std::vector<char> log(logLen);
        glGetShaderInfoLog(shader, logLen, NULL, log.data());
        std::cerr << "Error compilando shader (" << filepath << "):\n" << log.data() << "\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}


// Creación de programa de shaders
GLuint createShaderProgram()
{
    GLuint vert = compileShader("vertex.shader", GL_VERTEX_SHADER);
    GLuint frag = compileShader("fragment.shader", GL_FRAGMENT_SHADER);
    GLuint tesc = compileShader("tesc.shader", GL_TESS_CONTROL_SHADER);
    GLuint tese = compileShader("tese.shader", GL_TESS_EVALUATION_SHADER);

    if (!vert || !frag || !tesc || !tese) {
        std::cerr << "Al menos un shader no compiló. Abortando creación de programa.\n";
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glAttachShader(program, tesc);
    glAttachShader(program, tese);

    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);
        std::vector<char> log(logLen);
        glGetProgramInfoLog(program, logLen, NULL, log.data());
        std::cerr << "Error linkeando program:\n" << log.data() << "\n";
        glDeleteProgram(program);
        program = 0;
    }

    // Limpiar shaders
    glDeleteShader(vert);
    glDeleteShader(frag);
    glDeleteShader(tesc);
    glDeleteShader(tese);

    return program;
}

// Vertices del hexagono
std::vector<float> hexagonVertices = {
     0.5f, 0.0f, 0.0f,
     0.25f, 0.43f, 0.0f,
    -0.25f, 0.43f, 0.0f,
    -0.5f, 0.0f, 0.0f,
    -0.25f,-0.43f, 0.0f,
     0.25f,-0.43f, 0.0f
};

int main()
{
    // Inicializar GLFW
    if (!glfwInit()) {
        std::cerr << "Error inicializando GLFW\n";
        return -1;
    }

    // Petición de OpenGL 4.3 core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Creación de ventana
    GLFWwindow* window = glfwCreateWindow(800, 600, "Ejercicio 8 - OpenGL Teselacion (GLAD)", NULL, NULL);
    if (!window) {
        std::cerr << "No se pudo crear la ventana GLFW\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Carga los punteros de función de OpenGL con glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Fallo cargando GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL " << glGetString(GL_VERSION) << " - Renderer: " << glGetString(GL_RENDERER) << "\n";

    // Creación de VAO / VBO
    GLuint VAO = 0, VBO = 0;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, hexagonVertices.size() * sizeof(float), hexagonVertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // Verificación de shaders
    GLuint program = createShaderProgram();
    if (!program) {
        std::cerr << "Programa shader no creado. Revisa errores anteriores.\n";
        glDeleteBuffers(1, &VBO);
        glDeleteVertexArrays(1, &VAO);
        glfwTerminate();
        return -1;
    }

  

    // Tessellation - Parametros

    glDrawArrays(GL_PATCHES, 0, 6);

    // No entiendo porque glDrawArrays(GL_PATCHES, 0, 6); ENVÍA un patch¿? 
    // Debería ser glDrawArrays(GL_PATCHES, 0, 6 * 1);  --- Pero eso no sirve 
    
    glPatchParameteri(GL_PATCH_VERTICES, 1); // Funcional, 1 vértice por patch!!! ahora cada línea la genera TES usando tess coords y no entiendo muy bien por qué¿?
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Fundamental para visualizar el efecto de la teselación
    glLineWidth(2);

    
  
    // Render loop
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(VAO);

   // dibujar patches (6 vértices)
        glDrawArrays(GL_PATCHES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Lipieza final
    glDeleteProgram(program);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
