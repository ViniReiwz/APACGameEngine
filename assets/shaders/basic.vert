#version 330 core

layout(location = 0) in vec3 aPos;  // Isso aqui indica que o número de encaixe (como se fosse a porta de comunicação de uma rede) é a location 0, e que o shader recebe do meu código C (diretiva in) uma variável de 3 coordenadas e nomeio-a aPos;

void main()
{
    // glPosintion vai posicionar o vertex nas posição quaternion especificada.
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}