#version 460 core

layout(local_size_x = 8, local_size_y = 8) in;

layout(rgba32f, binding = 0) uniform writeonly image2D uImage;

uniform float uTime = 0.0f;

void main()
{
// [
    ivec2 pixel = ivec2(gl_GlobalInvocationID.xy);
    ivec2 size = imageSize(uImage);

    if (any(greaterThanEqual(pixel, size)))
    {
        return;
    }

    vec2 UV = (vec2(pixel) + 0.5) / vec2(size.x);

    float ratio = float(size.x) / float(size.y);
// ]


    vec3 col = vec3(UV, sin(uTime));


// [
    imageStore(uImage, pixel, vec4(col, 1.0));
// ]
}
