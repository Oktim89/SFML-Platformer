uniform sampler2D texture;

void main()
{
// Sample the color from the texture
	vec4 color = texture2D(texture, gl_TexCoord[0].st);

	// Invert the color
	color.rgb = vec3(1.0);
	// Output the final color
	gl_FragColor = color * gl_Color;


}