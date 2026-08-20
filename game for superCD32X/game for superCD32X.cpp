// game for superCD32X.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include<iostream> 
#include<glew.h>
#include<glut.h> 
#include<glu.h>  
#include<vector> 
#include<math.h>  
#include<Windows.h>
#define STB_IMAGE_IMPLEMENTATION
#include"stb_image.h"   
#define TINYOBJLOADER_IMPLEMENTATION 
#include"tiny_obj_loader.h" 
#include<al.h> 
#include<alc.h> 
#define DR_WAV_IMPLEMENTATION 
#include"dr_wav.h"  
#define rads 3.1415/180  
#include<glm/vec3.hpp>
#include<glm/vector_relational.hpp>
ALuint buffer1, buffer2, buffer3, buffer4,buffer5,source1, source2, source3, source4,source5,fallSource,fallBuffer; 
ALuint newBuffers[37], newSources[37];
ALuint speechbuffer, speechsource,touchedSources[3],touchedBuffers[3];
ALCcontext* context = nullptr;  
ALCdevice* device = nullptr;
float wx, wy, wz;   
float px, py, pz;  
float oldpx, oldpz,oldpy;
float vx,vy, vz; 
int level = 0; 
int jump ;
float Wrotation = 0; 
float Wrotation2 = 0;
float playerspeed;  
float pt1, pt2;
float animstate=0; 
float jumpPower=100;
bool animOnorOff;  
bool playeranim;    
float playerhealth; 
float camX, camY, camZ ; 
float tc1 = 0, tc2 = 1, tc3 = 0;
float trX = 0, trY = 0, trZ = 0;
bool onsomething = false;
bool gravity = true; 
bool mouseclick1 = false; 
bool hasShoes;
bool martianEvent;
float l1 = trY - 2, l2 = trY - 2, l3 = trY - 2;
float randomrotation = 0,rot2;
float playeranimstate = 0; 
GLuint playersprite,playtex1,playtex2,playtex3,playtex4;
GLuint textures[37];
GLuint shoetex;;
GLuint lobbytex;
 
struct Model
{ 
	float mx, my, mz;  
	float rotation; 
	float size;  
	 std::string path;
	int color;
	std::vector<tinyobj::real_t>vertices;    
	std::vector<tinyobj::real_t>normals;
	GLuint vbos[2];

	void objload() 
	{ 
		tinyobj::attrib_t atrib;
		std::vector<tinyobj::shape_t> shapes;
		std::vector<tinyobj::material_t> materials;
		std::string warn, err;

		bool ret = tinyobj::LoadObj(&atrib, &shapes, &materials, &warn, &err, path.c_str());

		if (!ret) exit(1);

		vertices.clear();
		normals.clear();

		for (const auto& shape : shapes) {
			for (const auto& index : shape.mesh.indices) {
				int vIdx = 3 * index.vertex_index;
				vertices.push_back(atrib.vertices[vIdx + 0]);
				vertices.push_back(atrib.vertices[vIdx + 1]);
				vertices.push_back(atrib.vertices[vIdx + 2]);

				int nIdx = 3 * index.normal_index;
				normals.push_back(atrib.normals[nIdx + 0]);
				normals.push_back(atrib.normals[nIdx + 1]);
				normals.push_back(atrib.normals[nIdx + 2]);
			}
		}

		glGenBuffers(2, vbos);

		// Vertex buffer
		glBindBuffer(GL_ARRAY_BUFFER, vbos[0]);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

		// Normal buffer
		glBindBuffer(GL_ARRAY_BUFFER, vbos[1]);
		glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(float), normals.data(), GL_STATIC_DRAW);  
	} 
	void illustrator()
	{ 
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glPushMatrix();  
		glEnableClientState(GL_VERTEX_ARRAY); 
		glEnableClientState(GL_NORMAL_ARRAY); 

		glTranslatef(mx,my,mz); 
		glRotatef(rotation,0,1,0); 
		glScalef(size,size,size);
		if (color == 0)
			glColor3f(1,0,0); 
		else if (color == 1)
			glColor3f(0, 1, 0); 
		else if (color == 2)
			glColor3f(0, 0, 1); 
		else if (color == 3)
			glColor3f(1, 0, 1); 
		else if (color == 4)
			glColor3f(0, 1, 1); 
		 if (color == 5)
		{
			color = rand() % 5;
		}
		glBindBuffer(GL_ARRAY_BUFFER,vbos[0]);
		glVertexPointer(3,GL_FLOAT,0,0); 

		glBindBuffer(GL_ARRAY_BUFFER, vbos[1]);
		glNormalPointer(GL_FLOAT, 0, 0);

		glDrawArrays(GL_TRIANGLES, 0, vertices.size()/3); 

		glDisableClientState(GL_VERTEX_ARRAY);
		glDisableClientState(GL_NORMAL_ARRAY);
		glPopMatrix();
	}

};
Model player,crazy1,shoes,roket;
std::vector<Model>models;
bool collision(float x, float y, float z, float x1, float x2, float y1, float y2, float z1, float z2)
{
	return(x > x1 && x<x2 && y>y1 && y<y2 && z>z1 && z < z2);
};

struct tripods
{ 
	float trix; 
	float triy; 
	float triz;  
	const char* type;
	float health = 73;
	Model tripper;
	void tridraw()
	{ 
		if (health > 0)
		{
			//distance to player 
			float dx = px - tripper.mx;
			float dy = py - tripper.my;
			float dz = pz - tripper.mz;
			float DTP = sqrt(dx * dx + dy * dy + dz * dz);
			static bool move = false;
			if (martianEvent == false)
			{
				if (DTP < 37)
				{
					if (DTP < 3)
					{
						move = false;
					}
					else
					{
						move = true;
					}
				}
				if (move == true)
				{
					tripper.mx += 0.1 * dx / DTP;
					tripper.mz += 0.1 * dz / DTP;
					float trirot = atan2(dx, dz) * (180 / 3.1415);
					if (type == "trippy")
						tripper.rotation = -trirot;
					if (type == "wacky")
						tripper.rotation = trirot + 270;
				}
			}
			
			if (hasShoes == true)
			{
				if (collision(px, py, pz, trix - 4, trix + 4, triy-7, triy + 12, triz - 4, triz + 4))
				{
					vx = 3 * dx / DTP;vx = 7 * dy / DTP;vz = 3 * dz / DTP;
					health -= 1;
					std::cout << "MY DIH!!!!" << health << "\n";
				} 
			}
			if (DTP < 10)
			{
				px += 0.37 * dx / DTP;pz += 0.37 * dz / DTP;
				ALint state;
				alGetSourcei(touchedSources[1], AL_BUFFER, &state);
				if(state!=AL_PLAYING)
				alSourcePlay(touchedSources[1]);
			}
				
			tripper.illustrator();
		}
	} 
	void initialDraw()
	{ 
		if (type == "wacky")
		{
			tripper.path = "C:/Commonstuff/WACKWALKER.obj";
			tripper.color = 1;
			tripper.size = 3;
			tripper.rotation = 0;
			tripper.mx = trix;
			tripper.my = triy;
			tripper.mz = triz;
		}
		else if (type == "trippy")
		{
			tripper.path = "C:/Users/Andrew Alexander/source/repos/game for superCD32X/triptanium.obj";
			tripper.color = 1;
			tripper.size = 1;
			tripper.rotation = 0;
			tripper.mx = trix;
			tripper.my = triy;
			tripper.mz = triz;
		}
		
		tripper.objload();
	} 
};
std::vector<tripods>trips; 

struct movement
{ 
	bool forward, back, left, right, up, down;
}; 

movement MOV = {false,false,false,false,false,false};
GLuint loadTexture(const char* filename)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	int Twidth, Theight, nrChannels;
	unsigned char* data = stbi_load(filename, &Twidth, &Theight, &nrChannels, 0); // ← detect channels

	if (!data)
	{
		std::cerr << "[ERROR] Failed to load texture: " << filename << std::endl;
		std::cerr << "Ensure the texture file exists and the path is correct!" << std::endl;
		exit(1); // Exit the program if texture fails to load
	}

	GLenum format = (nrChannels == 4) ? GL_RGBA :
		(nrChannels == 3) ? GL_RGB :
		(nrChannels == 1) ? GL_RED:GL_RED; 
	GLenum internalFormat = (nrChannels == 4) ? GL_SRGB_ALPHA :
		(nrChannels == 3) ? GL_SRGB : format;

	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, Twidth, Theight, 0, format, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	stbi_image_free(data);
	//	std::cout << "Loaded texture: " << filename << std::endl;

	return textureID;
}
bool loadwavfile(const char*filename,ALuint* Buffer,ALuint* Source)
{
	drwav_int16* pcmData;
	unsigned int channels, sampleRate;
	drwav_uint64 totalSampleCount;

	pcmData = drwav_open_file_and_read_pcm_frames_s16(filename, &channels, &sampleRate, &totalSampleCount, NULL);
	if (!pcmData) {
		std::cerr << "Failed to load WAV file.\n";
		return false;
	}

	ALenum format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
	ALsizei dataSize = static_cast<ALsizei>(totalSampleCount * channels * sizeof(drwav_int16));

	alGenBuffers(1,Buffer);
	alBufferData(*Buffer, format, pcmData, dataSize, sampleRate);
	drwav_free(pcmData, NULL);

	alGenSources(1, Source);
	alSourcei(*Source, AL_BUFFER, *Buffer);

	return true;
}
bool ifdist(float x,float y,float z,float x2,float y2,float z2,float threshold)
{
	float dx = x - x2;
	float dy = y - y2;
	float dz = z - z2;
	float Dist = dx + dy + dz; 
	return Dist < threshold;
} 
struct block
{
	float bx, by, bz; 
	int tex;
	void blockDraw()
	{
		if (ifdist(px, py, pz, bx, by, bz, 14))
		{
			glPushMatrix();
			glEnable(GL_TEXTURE_2D);
			glBindTexture(GL_TEXTURE_2D, textures[tex]);
			glTranslatef(bx, by, bz);
			glScalef(2, 0.5, 2);
			glutSolidCube(1);
			glDisable(GL_TEXTURE_2D);
			if (collision(px, py, pz, bx - 2, bx + 2, by - 0.5, by + 0.5, bz - 2, bz + 2))
			{
				onsomething = true;
				py = by + 0.1;
			}
			glPopMatrix();
		}	
	} 
};
std::vector<block>blockz; 
bool initoal()
{
	device = alcOpenDevice(NULL); 
	if (!device) { std::cerr << "Failed to open audio device.\n"; return false; }

	context = alcCreateContext(device, NULL);
	if (!context || !alcMakeContextCurrent(context)) {
		std::cerr << "Failed to create or set OpenAL context.\n";
		return false;
	}

	// Good to go!
	return true;
}

void sprite(float sx, float sy, float sz, float scalex, float scaley, float scalez, int tex)
{
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[tex]);
	glTranslatef(sx, sy, sz);
	glScalef(scalex, scaley, scalez);
	float distx = px - sx;
	float disty = py - sy;
	float distz = pz - sz; 
	float SpriteAngle = atan2(distx, distz) * 180 / 3.14159;
	glRotatef(SpriteAngle, 0, 1, 0);
	glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);glVertex3f(1, 1, 0);
	glTexCoord2f(1, 0); glVertex3f(-1, 1, 0);
	glTexCoord2f(1, 1); glVertex3f(-1, -1, 0);
	glTexCoord2f(0, 1); glVertex3f(1, -1, 0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}

struct physObj
{
	glm::vec3 pos;
	glm::vec3 rotation;
	glm::vec3 scale;
	int tex;
	float vx, vy, vz;
	void PO_Draw()
	{ 
		float dx = px - pos.x;
		float dy = py - pos.y;
		float dz = pz - pos.z; 
		float Distance = sqrt(dx*dx+dy*dy+dz*dz);
		pos.x += vx;
		pos.y += vy; 
		pos.z += vz;
		if (collision(px,py,pz,pos.x-scale.x,pos.x+scale.x,pos.y-scale.y,pos.y+scale.y,pos.z-scale.z,pos.z+scale.z))
		{
			vx += dx / Distance; 
			vy += dy / Distance; 
			vz += dz / Distance; 
			if (rotation.z == 6)
			{
				playerhealth -= 0.1;
				alSourcePlay(newSources[1]);
			}
		} 
		vx *= 0.9; 
		vy *= 0.9; 
		vz *= 0.9;
		sprite(pos.x,pos.y,pos.z,scale.x,scale.y,scale.z,tex);
	}
}; 
std::vector<physObj>POz; 
void shutup()
{
	alcMakeContextCurrent(NULL);  
	alcDestroyContext(context);
	alcCloseDevice(device); 
}

void playercontrol()
{   
	if (MOV.forward)
	{
		vz -= playerspeed;  
		playeranim = true;  
		
	}  
	if (MOV.back)
	{
		vz += playerspeed; 
		playeranim = true; 
		
	} 
	if (MOV.right)
	{
		vx += playerspeed; 
		playeranim = true; 
		
	} 
	if (MOV.left)
	{
		vx -= playerspeed; 
		playeranim = true; 
		
	}

	pz += vz;
	py += vy;
	px += vx;
}

void flooringtiles(float floorsize,float X,float Y,float Z,GLuint tex)
{
	if (ifdist(px, py, pz, X, Y, Z, 7*floorsize))
	{
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, tex);

		glPushMatrix();

		glColor3f(1, 1, 1);
		glTranslatef(X, Y, Z);

		glBegin(GL_QUADS);
		glTexCoord2f(1, 1); glVertex3f(floorsize, 0, -floorsize);
		glTexCoord2f(0, 1); glVertex3f(-floorsize, 0, -floorsize);
		glTexCoord2f(0, 0); glVertex3f(-floorsize, 0, floorsize);
		glTexCoord2f(1, 0); glVertex3f(floorsize, 0, floorsize);
		glEnd();

		if (collision(px, py, pz, X - floorsize, X + floorsize, Y - 1, Y - 0.1, Z - floorsize, Z + floorsize))
		{
			onsomething = true;
			py = Y - 0.1;
		}

		glPopMatrix();
		glDisable(GL_TEXTURE_2D);
	}
	
}

void skybox(int tex)
{
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[tex]);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glScalef(10, 10, 10);
	glColor4f(1, 1, 1, 1);
	glBegin(GL_POLYGON); // Front face
	glTexCoord2f(1, 1); glVertex3f(-1.0f, -1.0f, 1.0f);
	glTexCoord2f(0, 1); glVertex3f(1.0f, -1.0f, 1.0f);
	glTexCoord2f(0, 0); glVertex3f(1.0f, 1.0f, 1.0f);
	glTexCoord2f(1, 0);    glVertex3f(-1.0f, 1.0f, 1.0f);
	glEnd();

	glBegin(GL_POLYGON); // Back face

	glTexCoord2f(0, 0); glVertex3f(-1.0f, -1.0f, -1.0f);
	glTexCoord2f(1, 0);glVertex3f(-1.0f, 1.0f, -1.0f);
	glTexCoord2f(1, 1);glVertex3f(1.0f, 1.0f, -1.0f);
	glTexCoord2f(0, 1); glVertex3f(1.0f, -1.0f, -1.0f);
	glEnd();

	glBegin(GL_POLYGON); // Top face

	glTexCoord2f(0, 0);glVertex3f(-1.0f, 1.0f, -1.0f);
	glTexCoord2f(1, 0);glVertex3f(-1.0f, 1.0f, 1.0f);
	glTexCoord2f(1, 1);glVertex3f(1.0f, 1.0f, 1.0f);
	glTexCoord2f(0, 1);glVertex3f(1.0f, 1.0f, -1.0f);
	glEnd();


	glBegin(GL_POLYGON); // Bottom face

	glTexCoord2f(0, 0);glVertex3f(-1.0f, -1.0f, -1.0f);
	glTexCoord2f(1, 0);glVertex3f(1.0f, -1.0f, -1.0f);
	glTexCoord2f(1, 1);glVertex3f(1.0f, -1.0f, 1.0f);
	glTexCoord2f(0, 1); glVertex3f(-1.0f, -1.0f, 1.0f);
	glEnd();


	glBegin(GL_POLYGON); // Right face

	glTexCoord2f(0, 0); glVertex3f(1.0f, -1.0f, -1.0f);
	glTexCoord2f(1, 0);glVertex3f(1.0f, 1.0f, -1.0f);
	glTexCoord2f(1, 1);glVertex3f(1.0f, 1.0f, 1.0f);
	glTexCoord2f(0, 1);glVertex3f(1.0f, -1.0f, 1.0f);
	glEnd();


	glBegin(GL_POLYGON); // Left face

	glTexCoord2f(0, 0); glVertex3f(-1.0f, -1.0f, -1.0f);
	glTexCoord2f(1, 0); glVertex3f(-1.0f, -1.0f, 1.0f);
	glTexCoord2f(1, 1);glVertex3f(-1.0f, 1.0f, 1.0f);
	glTexCoord2f(0, 1);glVertex3f(-1.0f, 1.0f, -1.0f);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix(); 
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);

}

void camera()
{
	float camDistance =10.0f;  // Behind the player
	float camHeight = 5.0f;     // Above the player

	float rad = Wrotation * 3.1415926f / 180.0f;
	float Yrad = Wrotation2 * 3.1415926f / 180.0f;
	 camX = px - sin(rad) * camDistance;
	 camY = py -sin(Yrad)*camDistance*9;
	 camZ = pz - cos(rad) * camDistance;
}

void shoeItem(float spx,float spy,float spz)
{
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	if (hasShoes == false)
	{
		playerspeed = 0.01;
		jumpPower = 1.37;
		glBindTexture(GL_TEXTURE_2D, shoetex);
		glTranslatef(spx, spy, spz);
		glColor3f(1, 1, 1);
		glutWireCube(1);
		glRotatef(Wrotation, 1, 1, 1);
		glBegin(GL_QUADS);
		glTexCoord2i(1, 0);	glVertex3f(1, -1, 0);
		glTexCoord2i(0, 0);glVertex3f(-1, -1, 0);
		glTexCoord2i(0, 1);glVertex3f(-1, 1, 0);
		glTexCoord2i(1, 1);glVertex3f(1, 1, 0);
		glEnd();
		if (collision(px, py, pz, spx - 3, spx + 3, spy - 3, spy + 3, spz - 3, spz + 3))
			hasShoes = true;
	}
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}
void ShoePower()
{
	if (hasShoes == true)
	{  
		playerspeed = 0.037; 
		jumpPower = 10;
		shoes.mx = px;
		shoes.my = py+1;
		shoes.mz = pz;
		shoes.color = 1;
		shoes.size = 1;
		shoes.rotation = -player.rotation;
	}
	shoes.illustrator();
}

void maincharacter()
{
	glPushMatrix(); 
	float pmy = py + 1;
	player.color = 2; 
	player.mx = px;  
	player.size = 2;
	player.my = pmy;
	player.mz = pz;    
	oldpx = px;oldpz = pz;oldpy = oldpy;

	if (MOV.left == true)
	{
		player.rotation = 0;  
		if (player.path == "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
		{
			player.rotation = 180;
		}
	}
	else if (MOV.right == true)
	{
		player.rotation = 180; 
		if (player.path == "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
		{
			player.rotation = 0;
		}
	} 
	else if (MOV.back == true)
	{
		player.rotation = 90; 
		if (player.path == "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
		{
			player.rotation = -90;
		}
	}
	else if(MOV.forward==true)
	{
		player.rotation = -90; 
		if (player.path == "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
		{
			player.rotation = 90;
		}
	} 
	if (player.path == "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
	{
		player.color = 1; 
		player.size = 3;
	}
	player.illustrator(); 
	glPopMatrix();
}

void text(int tx,int ty,const char *string)
{
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity(); 
	gluOrtho2D(0, 7,0,7);
	glMatrixMode(GL_MODELVIEW); 
	glPushMatrix();
	glLoadIdentity();
	glColor3f(1, 1, 1);
	glRasterPos2i(tx, ty);
	for (int i = 0;string[i]!='\0';i++)
    {	
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, (int)string[i]);
	} 
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void tricolor()
{
	float distx = px - trX;
	float distz = pz - trZ;
	float disty = py - trY;
	float Dist = sqrt((distx * distx) + (distz * distz) + (disty * disty));
	if (Dist > 10)
	{
		tc1 += 0.01;
		tc2 -= 0.01;
		tc3 -= 0.01; 
		if (tc1 > 1)
		{
			tc1 = 1;
		}
	} 
	
	if (tc2 < 0)
	{
		tc2 = 0;
	}
	if (tc3 < 0)
	{
		tc3 = 0;
	} 
	if (tc1 < 0)
	{
		tc1 = 0;
	}
	if (Dist < 10)
	{
		tc1 -= 0.01;
		tc2 -= 0.01;
		tc3 += 0.01; 
		if (tc3 > 1)
		{
			tc3 = 1;
		} 
	} 
	
}

void platform(float X,float Y,float Z)
{
	glPushMatrix(); 
	glTranslatef(X, Y, Z); 
	glScalef(1, 0.5, 1);
	glRotatef(randomrotation,0,1,0);  
	glColor3f(1, 1, 1);
	glutWireCube(2);

	if (collision(px, py, pz, X - 2, X + 2, Y - 0.5, Y, Z - 2, Z + 2))
	{
		onsomething = true; 
		py = Y;
	}
	glPopMatrix();
}

void light()
{ 
	glShadeModel(GL_SMOOTH);    // Smooth shading
	glEnable(GL_NORMALIZE); 

	GLfloat light_pos[] = { 0.0f, 5.0f, 5.0f, 1.0f };  // Positional light
	GLfloat light_diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // White diffuse light
	GLfloat light_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f }; // Dim ambient light
	GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Specular highlight
	GLfloat shiny[] = {50};
	glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
	glMaterialfv(GL_FRONT_AND_BACK,GL_SHININESS,shiny);
}
void titlesign()
{
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, lobbytex);
	glColor3f(1, 1, 1);
	glTranslatef(1, 1, -30); 
	glRotatef(randomrotation, 0, 0, 1); 
	glScalef(8, 7, 8);

	glBegin(GL_POLYGON);
	glTexCoord2f(0, 1); glVertex3f(1,1,1);
	glTexCoord2f(1, 1); glVertex3f(-1,1,1);
	glTexCoord2f(1, 0); glVertex3f(-1,-1,1);
	glTexCoord2f(0, 0); glVertex3f(1,-1,1);
	glEnd();


	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}
void crazyHEAD(float chx,float chy,float chz)
{
	float distx = px - chx;
	float disty = py - chy;
	float distz = pz - chz;
	float Dist = sqrt(distx*distx+disty*disty+distz*distz);
	crazy1.color = rand() % 2;
	crazy1.mx = chx;
	crazy1.my = chy;
	crazy1.mz = chz; 
	crazy1.size = 4; 
	crazy1.rotation = (atan2(distx, distz)*(180/3.1415))-90;
	if (Dist < 12)
	{
		ALint state;
		alGetSourcei(speechsource, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
		{
			alSourcePlay(speechsource);
		}
	}
	crazy1.illustrator();
}
void teleporter(float x,float y, float z,int nextlevel)
{
	glPushMatrix(); 
	GLfloat light_pos[] = { 0.0f, 5.0f, 5.0f, 1.0f };  // Positional light
	glLightfv(GL_LIGHT1,GL_POSITION,light_pos); 
	if (rot2 > 90)
	{
		glColor3f(0, 0, 1);
	}  
	if (rot2 > 180)
	{
		glColor3f(1, 0, 0);
	} 
	if (rot2 > 200)
	{
		rot2 = 0;
	} 
	glTranslatef(x,y,z);
	glRotatef(rot2,1,1,1); 
	glutWireSphere(1,40,40);
	if (collision(px,py,pz,x-1,x+1,y-2,y+1,z-1,z+1))
	{
		level = nextlevel; 
		px = 0;
		py = 0; 
		pz = 0;
	}
	glPopMatrix();
}
void morph(float x,float y,float z,int type)
{  
	glEnable(GL_TEXTURE_2D);
	glPushMatrix(); 
	glTranslatef(x,y,z);  
	if(type==0)
	glBindTexture(GL_TEXTURE_2D,playtex1); 
	else if(type==1) 
		glBindTexture(GL_TEXTURE_2D, playtex4); 
	else if(type==2) 
		glBindTexture(GL_TEXTURE_2D, playtex2); 
	glScalef(0.7, 1, 1);
	glBegin(GL_QUADS);
	glTexCoord2f(0.3, 0); glVertex3f(1, 1, 1);
	glTexCoord2f(0.7, 0); glVertex3f(-1, 1, 1);
	glTexCoord2f(0.7, 1); glVertex3f(-1, -1, 1);
	glTexCoord2f(0.3, 1); glVertex3f(1, -1, 1);
	glEnd(); 
	glDisable(GL_TEXTURE_2D);
	glTranslatef(0,-1.5,0); 
	glScalef(1, 0.5, 1);
	glColor3f(0,1,1);
	glutSolidCube(1);
	float distx = px - x; 
	float distz = pz - z; 
	float disty = py - y; 
	float dist = sqrt(distx * distx + disty * disty + distz * distz);
	if (collision(px, py, pz, x - 1, x + 1, y - 4, y, z - 1, z + 1))
	{ 
		std::cout << "morphing time!\n";
		if (type == 0) {
			if (player.path != "C:/Users/Andrew Alexander/source/repos/game for superCD32X/guy23.obj")
			{
				player.path = "C:/Users/Andrew Alexander/source/repos/game for superCD32X/guy23.obj";
				player.objload();
			}
		}
		if (type == 1)
		{
			if (player.path != "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj")
			{
				player.path = "C:/Users/Andrew Alexander/source/repos/game for superCD32X/trippler.obj";
				player.objload();
			}
		}
		if (type == 2)
		{
			if (player.path != "C:/Users/Andrew Alexander/source/repos/game for superCD32X/tripod.obj")
			{
				player.path = "C:/Users/Andrew Alexander/source/repos/game for superCD32X/tripod.obj";
				player.objload();
			}
		}  
		vx += 0.4 * distx / dist; 
		py += 0.4 * disty / dist; 
		vz += 0.4 * distz / dist;
		Sleep(1000);  
	}

	glPopMatrix(); 
	
}
void rotatingPlatform(float x,float y, float z,float scale,const char *color,float speed,float radius)
{
	glPushMatrix();
	float time = glutGet(GLUT_ELAPSED_TIME);

	float rx = (x * cos(time*speed) - z * sin(time * speed))*radius;
	float rz = (x * sin(time*speed) + z * cos(time * speed))*radius;
	glTranslatef(x+rx,y,z+rz);
	glScalef(scale,scale/3,scale);
	
	if (color == "red")
	{
		glColor3f(1,0,0);
	}
	if (color == "blue")
	{
		glColor3f(0, 0, 1);
	}
	if (color == "green")
	{
		glColor3f(0, 1, 0);
	}
	if (color == "yellow")
	{
		glColor3f(1, 1, 0);
	}
	if (color == "white")
	{
		glColor3f(1, 1, 1);
	}
	if (color == "purple")
	{
		glColor3f(1, 0, 1);
	}
	glutSolidCube(1);
	
	if (collision(px, py, pz, (x+rx) - scale, (x+rx) + scale, y - (scale/2), y+(scale/3), (z+rz) - scale, (z+rz) + scale))
	{
		onsomething = true;
		py = y-(scale/9);
		px = x + rx;pz = z + rz;
	}
	glPopMatrix();
}
void CROSS()
{
	glPushMatrix(); 
	glTranslatef(0,1,40); 
	glRotatef(90, 0, 1, 0);
	glColor3f(1, 1, 1);  
	glPushMatrix(); 
	glTranslatef(0,-4,0);
	glScalef(4,25,4);
	glutSolidCube(1); 
	glPopMatrix();
	glRotatef(90, 1, 0, 0);   
	glScalef(4,16,4);
	glutSolidCube(1);
	glPopMatrix();
}
void wall(float wx, float wy, float wz, int type, float scale, GLuint tex)
{
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, tex);
	glPushMatrix();
	float distx = px - wx;
	float distz = pz - wz;
	float dist = sqrt(distx * distx + distz * distz);
	glColor3f(1, 1, 1);
	glTranslatef(wx, wy, wz);
	glScalef(scale, scale, scale);
	if (type == 1)
	{
		glBegin(GL_QUADS);
		glTexCoord2i(0, 1); glVertex3f(-1, -1, 0);
		glTexCoord2i(0, 0); glVertex3f(-1, 1, 0);
		glTexCoord2i(1, 0); glVertex3f(1, 1, 0);
		glTexCoord2i(1, 1); glVertex3f(1, -1, 0);
		glEnd();

		if (collision(px, py, pz, wx - scale, wx + scale, wy - scale-1, wy + scale-0.2, wz - 0.5, wz + 0.5))
		{
			px = oldpx;pz = oldpz; 
		}
	}
	if (type == 2)
	{
		glBegin(GL_QUADS);
		glTexCoord2i(0, 1); glVertex3f(0, -1, -1);
		glTexCoord2i(0, 0); glVertex3f(0, 1, -1);
		glTexCoord2i(1, 0); glVertex3f(0, 1, 1);
		glTexCoord2i(1, 1); glVertex3f(0, -1, 1);
		glEnd();

		if (collision(px, py, pz, wx - 0.5, wx + 0.5, wy - scale-1, wy + scale-0.5, wz - scale, wz + scale))
		{ 
			px = oldpx;pz = oldpz; 
		} 
		for (auto& po : POz)
		{
			float dx = po.pos.x - wx;
			float dy = po.pos.y - wy;
			float dz = po.pos.z - wz;
			float Dist = sqrt(dx*dx+dy*dy+dz*dz);
			if (Dist < po.scale.x)
			{
				if (collision(po.pos.x, po.pos.y, po.pos.z, wx - 0.5, wx + 0.5, wy - scale - 1, wy + scale - 0.5, wz - scale, wz + scale))
				{
					po.vx -= dx / Dist;
					po.vy -= dy / Dist;
					po.vz -= dz / Dist;
				}
			}
		}
	}

	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
} 
void walmart(float X,float Y,float Z)
{
	flooringtiles(9,X-9,Y+3,Z,textures[14]);
	flooringtiles(9, X-9, Y + 18,Z,textures[14]);
	wall(X-9,4.5,Z-9,1,9,textures[15]);
	wall(X-9, 4.5, Z+9, 1,9, textures[16]);
	wall(X-18, 4.5, Z, 2, 9, textures[15]);
	wall(X , 4.5, Z, 2, 9, textures[15]);
}
void building1(float bx,float by,float bz)
{
	glPushMatrix(); 
	flooringtiles(5,bx,by,bz,textures[8]);  
	flooringtiles(5,bx+5,by,bz,textures[8]);  
	flooringtiles(5, bx + 10, by, bz, textures[8]); 
	flooringtiles(5, bx + 15, by, bz, textures[8]);
	flooringtiles(5, bx + 20, by, bz, textures[8]);
	wall(bx, by+2.5, bz+5, 1, 4, textures[9]);  
	wall(bx+8, by + 2.5, bz + 5, 1, 4, textures[7]); 
	wall(bx + 16, by + 2.5, bz + 5, 1, 4, textures[7]);
	wall(bx + 24, by + 2.5, bz + 5, 1, 4, textures[10]);
	wall(bx + 32, by + 2.5, bz + 5, 1, 4, textures[7]); 
	wall(bx, by + 2.5, bz - 5, 1, 4, textures[9]);
	wall(bx + 8, by + 2.5, bz - 5, 1, 4, textures[7]);
	wall(bx + 16, by + 2.5, bz - 5, 1, 4, textures[7]);
	wall(bx + 24, by + 2.5, bz - 5, 1, 4, textures[10]);
	wall(bx + 32, by + 2.5, bz - 5, 1, 4, textures[7]); 
	flooringtiles(13, bx + 40, by, bz, textures[15]); 
	wall(bx + 40, by + 5, bz - 13, 1, 13, textures[11]);
	wall(bx + 40, by + 5, bz + 13, 1, 13, textures[11]);
	glPopMatrix();
} 
void rizzstage(float rsx,float rsy,float rsz)
{
	glPushMatrix();   
	randomrotation = 0; 
	flooringtiles(10,rsx-10,rsy-2,rsx+30,textures[4]);
	flooringtiles(3.5, rsx+9, rsy+6, rsz+5, textures[7]);
	wall(rsx+11, rsy+2, rsz+5, 2, 4, textures[5]);
	wall(rsx+7, rsy+2, rsz+5, 2, 4, textures[5]);
	glPopMatrix();
}
void rocket(float rx,float ry,float rz)
{
	static bool rocketLaunch = false;
	roket.color = 1;
	static float cy = ry;
		roket.mx = rx;
		roket.my = cy;
		roket.mz = rz;
	
	
	roket.rotation = 0;
	roket.size = 1;
	if (collision(px,py,pz,rx-7,rz+7,cy-7,cy+19,rz-7,rz+7))
	{
		rocketLaunch = true;
	}
	if (rocketLaunch == true)
	{
		py = roket.my+3;
		px = roket.mx; 
		pz = roket.mz;
		roket.my += 1;  
	} 
	if (roket.my > 100)
		level = 4; 
	roket.illustrator();
}
void snickerdoodle(float sx,float sy,float sz,int tex)
{
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[tex]);
	static float SX=sx, SY=sy, SZ=sz;
	glTranslatef(SX, SY, SZ);
	glScalef(1, 2, 1);
	float distx = px - sx;
	float disty = py - sy;
	float distz = pz - sz;
	float SpriteAngle = atan2(distx, distz)*(180 / 3.14159);
	glRotatef(SpriteAngle, 0, 1, 0);
	glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);glVertex3f(1, 1, 0);
	glTexCoord2f(1, 0); glVertex3f(-1, 1, 0);
	glTexCoord2f(1, 1); glVertex3f(-1, -1, 0);
	glTexCoord2f(0, 1); glVertex3f(1, -1, 0);
	glEnd();
	static bool forward = true; 
	static bool backward = false;
	static bool left = false;
	static bool right = false; 
	float speed = 0.1;
	float distanceX = sx + 7;
	float distanceZ = sz + 7;
	if (forward == true)
	{
		SZ += speed;
	}
	if (backward == true)
	{
		SZ -= speed;
	}
	if (right == true)
	{
	   SX += speed;
	}
	if (left == true)
	{
		SX -= speed;
	}
	if (SZ > distanceZ)
	{
		forward = false;
		backward = false;
		left = false;
		right = true;
	}
	if (SX > distanceX)
	{
		forward = false;
		backward = true;
		left = false;
		right = false;
	}

	if (SZ < -distanceZ)
	{
		forward = false;
		backward = false; 
		left = true;
		right = false;
	}
	if (SX < -distanceX && SZ < distanceZ)
	{
		forward = true;
		backward = false;
		left = false;
		right = false;
	}
	if (collision(px,py,pz,SX-2,SX+2,SY-4,SY+4,SZ-2,SZ+2))
	{
		alSourcePlay(newSources[4]);
		alSourcePause(newSources[4]);
		level = 1;
		std::cout << "GOD will refine you.\n";
	}
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}
void MovingPlatform(float X, float Y, float Z,const char* Type,float DistThreshold)
{
	glPushMatrix();
	static float mpX=X, mpZ=Z, mpY=Y;
	glTranslatef(mpX, mpY, mpZ);
	glScalef(1, 0.5, 1);
	glRotatef(randomrotation, 0, 1, 0);
	glColor3f(1, 1, 1);
	glutWireCube(2);
	if (Type == "Y")
	{
		float Ylimit = Y + DistThreshold;
		static bool up = true;
		static bool down = false;
        


	}
	if (collision(px, py, pz, mpX - 2, mpX + 2, mpY - 0.5, mpY, mpZ - 2, mpZ + 2))
	{
		onsomething = true;
		py = Y;
	}
	glPopMatrix();
}
void button(float x,float y,float z)
{
	glPushMatrix();
	glTranslatef(x,y,z);
	glScalef(2, 1, 2);
	glColor3f(0.3, 0.3, 0.3);
	glutSolidCube(1);
	glColor3f(1, 0, 0);
	glutSolidSphere(1,100,100);

	if (collision(px,py,pz,x-2,x+2,y-1,y+1,z-2,z+2))
	{
		martianEvent = true;
		ALint state;
		alGetSourcei(newSources[1],AL_BUFFER,&state);
		if(state!=AL_PLAYING)
		alSourcePlay(newSources[1]);
	}

	glPopMatrix();
}
void moon()
{
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[22]);

	glTranslatef(0, -12, 0);
	float timer = glutGet(GLUT_ELAPSED_TIME);
	glRotatef(timer, 0, 1, 0);
	glutSolidSphere(12, 370, 370);
	float dy = py + 12;
	float Distance = px+dy+pz;
	if (Distance >= 12)
	{
		gravity = false;
		
	}
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}
void moonTerrain(int R,int numSegments)
{
	glPushMatrix();

	for (int i = 0;i < numSegments;i++)
	{
		float angle = R * 3.14159 * i/ numSegments; 
		float X = R * cos(angle);
		float Z = R * sin(angle);
		blockz.push_back({X,0,Z,22});
	}

	glPopMatrix();
}

void nightmare()
{
	static float x=0, y=37, z=0;
	static int stage=0;  
	float dx = px - x; 
	float dy = py - y;
	float dz = pz - z; 
	float nightdir = sqrt(dx * dx + dy * dy + dz * dz);
	static float timer = 0; 
	static float timer2 = 0;
	static float timer3 = 0;
	switch (stage)
	{
	case(0):
	{ 
		static bool descent = true; 
		if (descent == true)
			y -= 0.3; 
		if (y > 7)
			descent = true;
		if (y <= 7)
		{
			descent = false; 
			stage = 1;
		}
	}
		break; 
	case(1):
	{
		timer += 0.3; 
		timer2 += 0.3;
		
		if (timer > 7)
		{
			x += 3*dx / nightdir;
			z += 3*dz / nightdir; 
			y += 3 * dy / nightdir;
			timer = 0;
		}
		if (timer2 > 120)
		{
			stage = 2;
		}
	}
	break;
	case(2):
	{
		timer3 += 0.1;
		timer2 += 0.1;
		if (timer3 > 3)
		{
			POz.push_back({ glm::vec3(x,y,z),glm::vec3(0,0,0),glm::vec3(1,1,1),rand() % 12,3 * dx / nightdir,3 * dy / nightdir,3 * dz / nightdir });
			timer3 = 0;
		}
		if (timer2 > 370)
		{
			timer2 = 0;
			stage = 1;
		}
	}
	break;
	}
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[21]);
	glTranslatef(x, y, z);
	glScalef(7,14,7);
	
	float SpriteAngle = atan2(dx,dz) * 180 / 3.14159;
	glRotatef(SpriteAngle, 0, 1, 0);
	glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);glVertex3f(1, 1, 0);
	glTexCoord2f(1, 0); glVertex3f(-1, 1, 0);
	glTexCoord2f(1, 1); glVertex3f(-1, -1, 0);
	glTexCoord2f(0, 1); glVertex3f(1, -1, 0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}
void stage()
{
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);    
	glLoadIdentity();
	text(500, 250, "rockets");
	camera();
  
	if (level == 1)
	{ 
		skybox(20);
		ALint state;
		alGetSourcei(source1, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
		{
			alSourcePlay(source1); 
			alSourcePause(source4); 
			alSourcePause(source2);
		}
		gluLookAt(camX, camY, camZ, px, py, pz, 0, 1, 0);
		playercontrol(); 
		platform(-5, 1, -4);
		platform(-5, 3, 1);
		platform(-8, 6, 1);
		flooringtiles(20, 0, -2, 0,textures[1]);
		light();  
		platform(10,-1,24);  
		platform(10,-1,30); 
		platform(10, -1,37);
		teleporter(10,1,40,2);  
		CROSS();  
		morph(1,1, -10, 1); 
		morph(5, 1, -10, 0); 
		rizzstage(-20,0,0); 
		crazyHEAD(-30,4,7);
		rotatingPlatform(-75, 0, 12, 2, "red", -0.002, 0.5);
		rotatingPlatform(-195, 0, 12, 2, "yellow", 0.001,0.5);
		flooringtiles(14,286,0,12,textures[8]);
		flooringtiles(7,-300,0,12,textures[8]);
		flooringtiles(7, -307, 0, 12, textures[8]);
		flooringtiles(7, -314, 0, 12, textures[8]);
		flooringtiles(7,-314,0,19,textures[8]);
		flooringtiles(7, -321, 0, 19, textures[8]);
		walmart(-320,0,12); 
		button(-323,0,12);
		trips[1].tridraw();
		for (auto& m : models)
		{
			m.illustrator();
		}
		ShoePower();
	}  

	if (level == 0)
	{
		titlesign(); 
		gravity = false;  
		light();
		py = 0;  
		px = 0; 
		pz = 0;
		ALint state;
		alGetSourcei(source4, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
		{
			alSourcePlay(source4); 
			alSourcePause(source1); 
			alSourcePause(source2);
			alSourcePause(source3);
			alSourcePause(speechsource);
		}
	}

    if (level == 2)
	{
		skybox(13);
		gluLookAt(camX, camY, camZ, px, py, pz, 0, 1, 0);
		playercontrol();
		flooringtiles(10, 0, -2, 0,textures[19]); 
		flooringtiles(5,70,-4,16,textures[8]);
		rocket(69,3,16);
		snickerdoodle(7,1,-3,18);
		building1(120,0,20);
		platform(12,-2,0); 
		platform(17,-2,0); 
		platform(23,-2,0);  
		platform(29,-2, 0); 
		platform(35, -2, 4);  
		platform(42, -2, 4);
		flooringtiles(8,54,-2,5,textures[19]);
		platform(70, -2, 7);
		platform(79, -2, 9);
		platform(85, -2, 13); 
		flooringtiles(7, 100, -2, 14,textures[19]);
		flooringtiles(5, 115, -2, 14, textures[19]);
		shoeItem(117,-1,14);
		//stairs 
		platform(190, 4, 20);
		platform(200,10,20);
		platform(210,15,20);
		platform(220, 20, 20);
		
		ALint state;
		alGetSourcei(source2, AL_SOURCE_STATE, &state);
		if (state != AL_PLAYING)
		{
			alSourcePlay(source2); 
			alSourcePause(source1);
		} 
		for (auto& T : trips)
		{
			T.tridraw();
		}
		light();
		ShoePower();
	}
	if (level == 4)
	{   
		ALint state;
		alGetSourcei(newSources[4],AL_PLAYING,&state); 
		if (state != AL_PLAYING)
			alSourcePlay(newSources[4]);
		skybox(13);
		gluLookAt(camX, camY, camZ, px, py, pz, 0, 1, 0);
		playercontrol(); 
		flooringtiles(3,0,7,0,textures[17]); 
		nightmare();  
		for (auto& o : POz)
			o.PO_Draw();
	//	sprite(0, 8, 0, 3, 7, 3, 21);
		static int radius = 0; 
		static float timer = 0;  
		while (radius < 37)
		{
			timer += 0.1;
			if (timer > 3)
			{
				radius = radius + 1;
				timer = 0;
			}
			moonTerrain(radius, 9 * (radius / 10));
		}	
		for (auto& b : blockz)
			b.blockDraw();
	}
	maincharacter();
	glutSwapBuffers(); 
	glFlush();
}

void starting()
{
	GLfloat pos[] = { px,py + 5,pz + 1,1 };
	GLfloat diffuse[] = { 0.8,0.8,0.8,1 };
	GLfloat specular[] = { 1,1,1,1 };
	GLfloat ambeint[] = { 0.2,0.2,0.2,1.0 };
	GLfloat matspec[] = { 1.0,1.0,1.0,1.0 };
	GLfloat shiny[] = { 64 };
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_COLOR_MATERIAL);
	glShadeModel(GL_SMOOTH);
	glColorMaterial(GL_FRONT, GL_SHININESS);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, shiny);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matspec);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambeint);
	glLightfv(GL_LIGHT0, GL_POSITION, pos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
	alGenSources(1, &source2);
	alGenSources(1, &source3);
	level = 4;
	wx = 0;  
	playerhealth = 10;
	wy = -1;  
	wz = 0;    
	px = 0; 
	if (level == 4)
		py = 38;
	else
		py = 0;
	jumpPower = 1.37;
	animOnorOff = false;  
	playeranim = false;
	playerspeed =0.01;   
	trips.push_back({137,3,2,"trippy"});
	trips.push_back({33,7,37,"wacky"});
	for (auto& T : trips)
	{
		T.initialDraw();
	}
	player.path = "C:/Users/Andrew Alexander/source/repos/game for superCD32X/guy23.obj"; 
	crazy1.path = "C:/Commonstuff/crazyguy.obj"; 
	crazy1.objload();
	roket.path = "C:/Commonstuff/Rocket1.obj"; 
	roket.objload();
	models.push_back({px,py,pz,180,0.3,"C:/Commonstuff/UltraTripod.obj",0}); 
	models.push_back({ 24, 0, 0, 0, 1, "C:/Commonstuff/metalsonic.obj", 2});
	for (auto& m : models)
	{
		m.objload();
	} 
	player.objload();
	shoes.path = "C:/Commonstuff/shoes.obj";
	shoes.objload();
	playtex1 = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/game for superCD32X/Geek.png"); 
	playtex2 = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/game for superCD32X/MechaG2.png"); 
	playtex3 = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/game for superCD32X/guys.png"); 
	playtex4 = loadTexture("C:/Commonstuff/trip1.png");
	textures[2] = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/elecgen.png");
	textures[1] = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/game for superCD32X/FLOORTEX.png");
	textures[3] = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/083.png");
	textures[4] = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/marble.jpg"); 
	textures[5] = loadTexture("C:/Commonstuff/BRICK.png"); 
	textures[6] = loadTexture("C:/Commonstuff/painting2.png"); 
	textures[7] = loadTexture("C:/Commonstuff/machine.png"); 
	textures[8] = loadTexture("C:/Commonstuff/baseplate.png"); 
	textures[9] = loadTexture("C:/Commonstuff/439.png"); 
	textures[10] = loadTexture("C:/Commonstuff/metallic.png");  
	textures[11] = loadTexture("C:/Commonstuff/041.png"); 
	textures[12] = loadTexture("C:/Commonstuff/trippers.png");
	textures[13] = loadTexture("C:/Commonstuff/greysky.png");
	textures[14] = loadTexture("C:/Commonstuff/concretefloor.jpg");
	textures[15] = loadTexture("C:/Commonstuff/whiteBRICKS.png");
	textures[16] = loadTexture("C:/Commonstuff/walmart_front.png"); 
	textures[17] = loadTexture("C:/Commonstuff/ROCKET1.png");
	textures[18] = loadTexture("C:/Commonstuff/Arkon1.png"); 
	textures[19] = loadTexture("C:/Commonstuff/circuitry.png"); 
	textures[20] = loadTexture("C:/Commonstuff/sky1.png");
	textures[21] = loadTexture("C:/Commonstuff/Nightmare.png");
	textures[22] = loadTexture("C:/Commonstuff/moon.png");
	shoetex = loadTexture("C:/Commonstuff/Xshoes.png");
	lobbytex = loadTexture("C:/Users/Andrew Alexander/source/repos/game for superCD32X/REALIZE.png");
}
void superkeys1(int key, int, int)
{
	if (key == GLUT_KEY_UP)
	{
		MOV.forward = true;
	}   
	if (key == GLUT_KEY_F1)
	{ 
		if (level == 0)
		{
			level = 1;
		}
	}
	if (key == GLUT_KEY_DOWN)
	{
		MOV.back = true;
	}

	if (key == GLUT_KEY_RIGHT)
	{
		MOV.right = true;
		
	} 

	if (key == GLUT_KEY_LEFT)
	{
		MOV.left = true;
	}
	glutPostRedisplay();
} 

void superkeys2(int key, int, int)
{
	if (key == GLUT_KEY_UP)
	{
		MOV.forward = false; 
	}

	if (key == GLUT_KEY_DOWN)
	{
		MOV.back = false; 
	}

	if (key == GLUT_KEY_RIGHT)
	{
		MOV.right = false;
	}

	if (key == GLUT_KEY_LEFT)
	{
		MOV.left = false; 
	}
	glutPostRedisplay();
}

void keys1(unsigned char key, int, int)
{ 
	if (key == 'w')
	{
		MOV.forward = true;
	}
	
	if (key == 's')
	{
		MOV.back = true;
	}

	if (key == 'd')
	{
		MOV.right = true;

	}

	if (key == 'a')
	{
		MOV.left = true;
	}
	if (key == 32)
	{ 
		if (jump == 1)
		{
			vy = jumpPower;
			alSourcePlay(source3); 
			onsomething = false;
		}
	} 
	glutPostRedisplay();
}

void keys2(unsigned char key,int,int)
{
	if (key == 'w')
	{
		MOV.forward = false;
	}

	if (key == 's')
	{
		MOV.back = false;
	}

	if (key == 'd')
	{
		MOV.right = false;

	}

	if (key == 'a')
	{
		MOV.left = false;
	}
}
 
void timetotime(int)
{
	glutPostRedisplay(); 
	glutTimerFunc(1000 / 60, timetotime, 0); 
	gravity = true; 
	tricolor();
	GLfloat pos[] = { px,py + 5,pz + 1,1 };
	glLightfv(GL_LIGHT0, GL_POSITION, pos);
	if (gravity == true)
	{
		py -= 0.13;
	}
	if (onsomething == true)
	{
		gravity = false;  
		jump = 1;
	}  
	if (onsomething == false)
	{
		jump = 0;
	} 
	switch (level)
	{
	case(1): 
	{
		if (py < -14)
		{
			level = 0;
			alSourcePlay(fallSource);
		}
	}
	break;  
	case(2):
	{

		if (py < -37)
		{
			level = 2;
			py = 0;px = 0;pz = 0;
			alSourcePlay(fallSource);
		}
	} 
	break; 
	case(4): 
	{
		if (py < -12)
		{
			px = 0,py = 7,pz = 0;
			alSourcePlay(fallSource);
		}
	} 
	break;
	}
	randomrotation += 2; 
	rot2 += 4;
	vx *= 0.94; 
	vy *= 0.73;
	vz *= 0.94; 
	models[0].rotation +=1;
}

void shapingitup(int W, int H)
{
	glViewport(0, 0, W, H);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, 16 / 9, 1,1000);
	glMatrixMode(GL_MODELVIEW);
}

void mousebuttons(int button,int state,int x,int y)
{
	if (button == GLUT_LEFT_BUTTON)
			mouseclick1 = true;
		if (button == GLUT_RIGHT_BUTTON)
			mouseclick1 = false;
}

void mouseControls(int mousex,int mousey)
{
	int alteredX = 500 - mousex;
	int alteredY = 250 - mousey; 
	if (mouseclick1 == true)
	{
		Wrotation += float(alteredX) / 100;
		Wrotation2 -= (float)alteredY / 400;
	}
}

void soundLoader()
{
	loadwavfile("C:/Commonstuff/crazyTalk2.wav", &speechbuffer, &speechsource);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/bonk.wav", &buffer5, &source5);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/backintime.wav", &buffer2, &source2);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/clockarena.wav", &buffer4, &source4);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/unsettle.wav", &buffer1, &source1);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/boing.wav", &buffer3, &source3);
	loadwavfile("C:/Commonstuff/buzz.wav", &newBuffers[1], &newSources[1]);
	loadwavfile("C:/Commonstuff/Chicken.wav", &newBuffers[2], &newSources[2]);
	loadwavfile("C:/Commonstuff/Explosion.wav", &newBuffers[3], &newSources[3]);
	loadwavfile("C:/Commonstuff/IfellOff.wav", &fallBuffer, &fallSource);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/touched.wav", &touchedBuffers[1], &touchedSources[1]);
	loadwavfile("C:/Users/Andrew Alexander/source/repos/game for superCD32X/molested.wav", &touchedBuffers[2], &touchedSources[2]);
	loadwavfile("C:/Commonstuff/TargetJingle.wav", &newBuffers[4], &newSources[4]);
}

int main(int argc, char* argv[])
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_STENCIL | GLUT_ALPHA);
	glutInitWindowSize(1000, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("SUPERCD32X");
	glewInit(); 
	starting();  
	initoal();  
	alSourcei(source1, AL_LOOPING, AL_TRUE); 
	alSourcei(source2, AL_LOOPING, AL_TRUE);  
	alSourcei(source4, AL_LOOPING,AL_TRUE); 
	soundLoader();
	atexit(shutup);
	glutReshapeFunc(shapingitup); 
	glutKeyboardFunc(keys1);
	glutKeyboardUpFunc(keys2);
	glutDisplayFunc(stage); 
	glutSpecialFunc(superkeys1);   
	glutMouseFunc(mousebuttons);
	glutPassiveMotionFunc(mouseControls); 
	glutSpecialUpFunc(superkeys2); 
	glutTimerFunc(0, timetotime, 0);
	
	glutMainLoop();
	return 0;
}
