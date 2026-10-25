#version 330 core

in vec2 fragUV;

uniform sampler2D colorTexture;

uniform float offsetX;
uniform float offsetY;

out vec4 outColor;

void main() {
    vec2 uv = fragUV + vec2(offsetX, offsetY);

    outColor = texture(colorTexture, uv);
}
