#version 330 core

in vec2 fragUV;

uniform sampler2D colorTexture;

out vec4 outColor;

void main() {
    outColor = texture(colorTexture, fragUV);
}
