#version 330 core

// Fragment Shader, responsável pela cor dos pixels

out vec4 FragColor; // Variável de outpu

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);   // Definição da cor em formato RGBA
}