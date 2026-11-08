#version 330 core

in vec2 fragUV;

uniform sampler2D colorTexture;

uniform float offsetX;
uniform float offsetY;
uniform vec2 spriteSize;
uniform int flipX;

out vec4 outColor;

void main() {
    vec2 textureDimensions = vec2(textureSize(colorTexture, 0));

    vec2 localUV = fragUV;

    if (flipX == 1) {
        localUV.x = 1.0 - localUV.x;
    }

    vec2 offset = vec2(
        offsetX,
        textureDimensions.y - offsetY - spriteSize.y
    );

    vec2 uv = (offset + localUV * spriteSize) / textureDimensions;
    outColor = texture(colorTexture, uv);

}
