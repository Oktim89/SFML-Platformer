//Utilities
uniform sampler2D texture;


uniform float time;
uniform float alpha;
uniform float edgeGlowStrength;
uniform vec2 t_size;
uniform float str;
//holocolor
uniform vec3 hologramColor; 

//Distortion
uniform float distortFreq;
uniform float distortSpeed;
uniform float distortAmp;

//scanlines
uniform float slDensity;
uniform float slSpeed;

//flicker amount
uniform float flSpeed;
uniform float flAmp;


void main()
{
	vec2 uv = gl_TexCoord[0].xy; // resolution of the teture
	float offset = sin(uv.y * distortFreq + time * distortSpeed)*distortAmp;
	uv.x+=offset;
	vec4 color = texture2D(texture, uv);
	vec3 scan = sin(uv.y * slDensity + time * slSpeed);
	scan =0.5 +(0.5 * scan); // normalises it back to 0,1
	color.rgb *= scan;

	float fl = sin(time * flSpeed)* flAmp;
	color.rgb *=(1+ fl);

	color.rgb*= hologramColor;

	color.a *= alpha;
	vec2 pixel = vec2(1.0/t_size.x, 1.0/t_size.y);
	vec2 left = clamp(uv-vec2(pixel.x,0.0),0.0,1.0);
	vec2 right = clamp(uv + vec2(pixel.x,0.0), 0.0,1.0);

	vec2 up = clamp(uv + vec2(0.0,pixel.y), 0.0 ,1.0);
	vec2 down = clamp(uv - vec2(0.0, pixel.y),0.0 , 1.0);

	float left_px = texture2D(texture,left);
	float right_px = texture2D(texture , right);
	float up_px = texture2D(texture, up);
	float down_px = texture2D(texture,down);
	float edge = abs(left_px - right_px) + abs(up_px - down_px);

	edge = smoothstep(0.1,1.0,edge);
	vec3 glowColor = vec3(0.2,0.8,1.0);
	vec3 final = color.rgb + glowColor * edge * str;
	
	gl_FragColor = vec4(color.rgb*final,color.a) * gl_Color;

	//output_color(color);
	

	//Need to save |Cmake again



}

