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
        // ...

        // Checar eventos e trocar buffer
        glfwSwapBuffers(window);
        glfwPollEvents();

    }
    
    glfwTerminate();
    return 0;
}