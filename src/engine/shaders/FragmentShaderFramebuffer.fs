#version 330 core


out vec4 FragColor;

in vec2 screenCoord;


uniform sampler2D screenTexture;
uniform sampler2D noisetexture;

uniform float iTime;
uniform int hp;
const float warp = 0.75;
const float scan = 0.25;




float scanline(vec2 uv) {
	return sin(320 * uv.y * 0.7 - iTime * 10.0);
}

float slowscan(vec2 uv) {
	return sin(320 * uv.y * 0.02 + iTime * 6.0);
}

vec2 colorShift(vec2 uv) {
	return vec2(
		uv.x,
		uv.y + sin(iTime)*0.02
	);
}

float noise(vec2 uv) {
	return clamp(texture(screenTexture, uv.xy + iTime*6.0).r +
		texture(screenTexture, uv.xy - iTime*4.0).g, 0.96, 1.0);
}

// from https://www.shadertoy.com/view/4sf3Dr
// Thanks, Jasper
vec2 crt(vec2 coord, float bend)
{
	// put in symmetrical coords
	coord = (coord - 0.5) * 2.0;

	coord *= 0.5;	
	
	// deform coords
	coord.x *= 1.0 + pow((abs(coord.y) / bend), 2.0);
	coord.y *= 1.0 + pow((abs(coord.x) / bend), 2.0);

	// transform back to 0.0 - 1.0 space
	coord  = (coord / 1.0) + 0.5;

	return coord;
}

vec2 colorshift(vec2 uv, float amount, float rand) {
	
	return vec2(
		uv.x,
		uv.y + amount * rand // * sin(uv.y * iResolution.y * 0.12 + iTime)
	);
}

vec2 scandistort(vec2 uv) {
	float scan1 = clamp(cos(uv.y * 2.0 + iTime), 0.0, 1.0);
	float scan2 = clamp(cos(uv.y * 2.0 + iTime + 4.0) * 10.0, 0.0, 1.0) ;
	float amount = scan1 * scan2 * uv.x; 
	
	uv.x -= 0.05 * mix(texture(screenTexture, vec2(uv.x, amount)).r * amount, amount, 0.9);

	return uv;
	 
}

float vignette(vec2 uv) {
	uv = (uv - 0.5) * 0.98;
	return clamp(pow(cos(uv.x * 3.1415), 1.2) * pow(cos(uv.y * 3.1415), 1.2) * 50.0, 0.0, 1.0);
}
vec2 curve(vec2 uv)
{
	uv = (uv - 0.5) * 2.0;
	uv *= 1.1;	
	uv.x *= 1.0 + pow((abs(uv.y) / 5.0), 2.0);
	uv.y *= 1.0 + pow((abs(uv.x) / 4.0), 2.0);
	uv  = (uv / 2.0) + 0.5;
	uv =  uv *0.92 + 0.04;
	return uv;
}

void main()
{   
    // BASICO
    //FragColor = texture(screenTexture, screenCoord);

    // COLOR INVERTIDO
    //FragColor = vec4(vec3(1.0-texture(screenTexture, screenCoord)), 1.0);

    
    // BLANCO Y NEGRO
    //float average = 0.2126 * FragColor.r + 0.7152 * FragColor.g + 0.0722 * FragColor.b;
    //float hpdone = clamp(hp,average,1.0);
    //FragColor = vec4(hpdone, hpdone, hpdone, 1.0)
    // squared distance from center



    /*  PANTALLA CRT
    vec2 uv = screenCoord.xy;
    vec2 dc = abs(0.5-uv);
    dc *= dc;
    
    // warp the fragment coordinates
    uv.x -= 0.5; uv.x *= 1.0+(dc.y*(0.3*warp)); uv.x += 0.5;
    uv.y -= 0.5; uv.y *= 1.0+(dc.x*(0.4*warp)); uv.y += 0.5;

    // sample inside boundaries, otherwise set to black
    if (uv.y > 1.0 || uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0)
        FragColor = vec4(0.0,0.0,0.0,1.0);
    else
    	{
        // determine if we are drawing in a scanline
        float apply = abs(sin(screenCoord.y)*0.5*scan);
        // sample the texture
    	FragColor = vec4(mix(texture(screenTexture,uv).rgb,vec3(0.0),apply),1.0);
        };

    */


	//OTRA CRT
    vec2 uv = screenCoord;
	vec2 sd_uv = scandistort(uv);
	vec2 crt_uv = crt(sd_uv, 2.0);
	
	vec4 color;
	
	//float rand_r = sin(iTime * 3.0 + sin(iTime)) * sin(iTime * 0.2);
	//float rand_g = clamp(sin(iTime * 1.52 * uv.y + sin(iTime)) * sin(iTime* 1.2), 0.0, 1.0);
	vec4 rand = texture(screenTexture, vec2(iTime * 0.01, iTime * 0.02));
	
	color.r = texture(screenTexture, crt(colorshift(sd_uv, 0.025, rand.r), 2.0)).r;
	color.g = texture(screenTexture, crt(colorshift(sd_uv, 0.01, rand.g), 2.0)).g;
	color.b = texture(screenTexture, crt(colorshift(sd_uv, 0.024, rand.b), 2.0)).b;	
		
	vec4 scanline_color = vec4(scanline(crt_uv));
	vec4 slowscan_color = vec4(slowscan(crt_uv));
	
	FragColor = mix(color, mix(scanline_color, slowscan_color, 0.5), 0.05) *
		vignette(uv);
	
	//fragColor = vec4(vignette(uv));
	//vec2 scan_dist = scandistort(uv);
	//fragColor = vec4(scan_dist.x, scan_dist.y,0.0, 1.0); 
 /*
	vec2 iResolution = vec2(420,240);
	vec2 q = screenCoord.xy / iResolution.xy;
    vec2 uv = q;
    uv = curve( uv );
    vec3 oricol = texture( screenTexture, vec2(q.x,q.y) ).xyz;
    vec3 col;
	float x =  sin(0.3*iTime+uv.y*21.0)*sin(0.7*iTime+uv.y*29.0)*sin(0.3+0.33*iTime+uv.y*31.0)*0.0017;

    col.r = texture(screenTexture,vec2(x+uv.x+0.001,uv.y+0.001)).x+0.05;
    col.g = texture(screenTexture,vec2(x+uv.x+0.000,uv.y-0.002)).y+0.05;
    col.b = texture(screenTexture,vec2(x+uv.x-0.002,uv.y+0.000)).z+0.05;
    col.r += 0.08*texture(screenTexture,0.75*vec2(x+0.025, -0.020)+vec2(uv.x+0.001,uv.y+0.001)).x;
    col.g += 0.05*texture(screenTexture,0.75*vec2(x+-0.022, -0.02)+vec2(uv.x+0.000,uv.y-0.002)).y;
    col.b += 0.08*texture(screenTexture,0.75*vec2(x+-0.02, -0.018)+vec2(uv.x-0.002,uv.y+0.000)).z;

    col = clamp(col*0.6+0.4*col*col*1.0,0.0,1.0);

    float vig = (0.0 + 1.0*16.0*uv.x*uv.y*(1.0-uv.x)*(1.0-uv.y));
	col *= vec3(pow(vig,0.3));

    col *= vec3(0.95,1.05,0.95);
	col *= 2.8;

	float scans = clamp( 0.35+0.35*sin(3.5*iTime+uv.y*iResolution.y*1.5), 0.0, 1.0);
	
	float s = pow(scans,1.7);
	col = col*vec3( 0.4+0.7*s) ;

    col *= 1.0+0.01*sin(110.0*iTime);
	if (uv.x < 0.0 || uv.x > 1.0)
		col *= 0.0;
	if (uv.y < 0.0 || uv.y > 1.0)
		col *= 0.0;
	
	col*=1.0-0.65*vec3(clamp((mod(screenCoord.x, 2.0)-1.0)*2.0,0.0,1.0));
	
    float comp = smoothstep( 0.1, 0.9, sin(iTime) );
 
	// Remove the next line to stop cross-fade between original and postprocess
//	col = mix( col, oricol, comp );

    FragColor = vec4(col,1.0); */
}