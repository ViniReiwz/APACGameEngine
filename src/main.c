#include "apacge_main.h"

void framebuffer_size_cb(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    // Inicializa o gereniador de janelass
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);  // Especifica a versão do OpenGL a ser utilziada (3.3)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // Seta o perfil para core

    GLFWwindow* window = glfwCreateWindow(800, 600, "AprendendoOpenGL", NULL, NULL); // Instancia a janela

    if(window == NULL)
    {
        printf("Falha ao criar janela do GLFW\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window); // Adiciona esta janela como contexto atual

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) // Inicializa o GLAD (gerencia ponteiros do openGl)
    {
        printf("Falha ao inicializar GLAD\n");
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_cb);


    while(!glfwWindowShouldClose(window))
    {
        // Processa os inputs
        processInput(window);

        // Lógica de renderização
        // Renderizando triângulo na tela

        // Definindo os vértices do triângul (coordenadas normalizadas entre -1 e 1 [NDC], x,y,z, respectivamente)
        float vertices[] = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f, 0.5f, 0.0f
        };

        // Gerando o VBO para enviar e armazenar os vértices na GPU
        unsigned int VBO = 0;   // Criando o buffer
        glGenBuffers(1, &VBO);

        // Especificandoo tipo de buffer (já que o openGL possui  vários tipos de buffer).  
        glBindBuffer(GL_ARRAY_BUFFER, VBO); // Apenas um VBO pode estar atrelado a cada tipo de buffer simultâneamente

        // Armazena os dados no buffer na memŕoia da GPU, referenciando-o pelo tipo, e pelo modo dde uso (no caso, GL_STATIC_DRAW)
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // Vertex shader =============================================================================

            const char* vrtxShaderSource = getShadersFromFile("./assets/shaders/basic.vert"); // Source do vertex shader

            // Análogamente ao VBO, cria um shader do tipo especificado (neste caso, um shader de vertex) e atribui o id à variavel vertexShader
            unsigned int vertexShader = 0;;
            vertexShader = glCreateShader(GL_VERTEX_SHADER);
            
            // Muda o código fonte a ser compilado do Shader Object referenciado
            glShaderSource(vertexShader, 1, &vrtxShaderSource, NULL);

            glCompileShader(vertexShader);  // Compila o código o Shader Object especificado

            free(vrtxShaderSource);

            int success;
            char infoLog[512];

            glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success); // Verifica se huve sucesso na compilação do shader

            if(!success)
            {
                glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
                printf("\nERROR::SHADER::VERTEX::COMPILATION_FAILED -- %s \n", infoLog);
            }
        // ===========================================================================================
        // Fragment shader ===========================================================================

            // Realiza o processo análogo mas com o Fragment Shader
            const char* fragShaderSrc = getShadersFromFile("./assets/shaders/basic.frag");

            unsigned int fragShader = 0;
            fragShader = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragShader, 1, &fragShaderSrc, NULL);
            glCompileShader(fragShader);

            glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success); // Verifica se huve sucesso na compilação do shader

            if(!success)
            {
                glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
                printf("\nERROR::SHADER::FRAGMENT::COMPILATION_FAILED -- %s \n", infoLog);
            }

        // ===========================================================================================
        // Shader Program ============================================================================

            unsigned int shaderProg = 0;
            shaderProg = glCreateProgram();
            glAttachShader(shaderProg, vertexShader);
            glAttachShader(shaderProg, fragShader);
            glLinkProgram(shaderProg);

            glDeleteShader(vertexShader);
            glDeleteShader(fragShader);

            glUseProgram(shaderProg);

        // ===========================================================================================

        // Checar eventos e trocar buffer
        glfwSwapBuffers(window);
        glfwPollEvents();

    }
    
    glfwTerminate();
    return 0;
}