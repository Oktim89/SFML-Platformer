uniform sampler2D texture;

void main()
{
// Sample the color from the texture
	vec4 color = texture2D(texture, gl_TexCoord[0].st);

	// Invert the color
	color.rgb = 1.0 - color.rgb;
	// Output the final color
	gl_FragColor = color * gl_Color;


}