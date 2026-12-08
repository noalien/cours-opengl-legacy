#include <GL/glut.h> 
#include <GL/gl.h>	
#include <GL/glu.h>
#include <stdio.h> 
#include <stdlib.h>
#include <unistd.h>

#define ESCAPE 27

int texture[1];
GLfloat z=-5.0;
GLfloat yrot=0.0;

struct Image {
  unsigned long sizeX;
  unsigned long sizeY;
  char *data;
};
typedef struct Image Image;


int ImageLoad(char *filename, Image *image) {
  FILE *file;
  unsigned long size;        
  unsigned long i;           
  unsigned short int planes; 
  unsigned short int bpp;
  char temp;
  
  if ((file = fopen(filename, "rb"))==NULL) {
    printf("File Not Found : %s\n",filename);
    return 0;
  }
  fseek(file, 18, SEEK_CUR);
  if ((i = fread(&image->sizeX, 4, 1, file)) != 1) {
    printf("Error reading width from %s.\n", filename);
    return 0;
  }
  if ((i = fread(&image->sizeY, 4, 1, file)) != 1) {
    printf("Error reading height from %s.\n", filename);
    return 0;
  }
  size = image->sizeX * image->sizeY * 3;
  if ((fread(&planes, 2, 1, file)) != 1) {
    printf("Error reading planes from %s.\n", filename);
    return 0;
  }
  if (planes != 1) {
    printf("Planes from %s is not 1: %u\n", filename, planes);
    return 0;
  }
  if ((i = fread(&bpp, 2, 1, file)) != 1) {
    printf("Error reading bpp from %s.\n", filename);
    return 0;
  }
  if (bpp != 24) {
    printf("Bpp from %s is not 24: %u\n", filename, bpp);
    return 0;
  }
  fseek(file, 24, SEEK_CUR);
  image->data = (char *) malloc(size);
  if (image->data == NULL) {
    printf("Error allocating memory for color-corrected image data");
    return 0;	
  }
  if ((i = fread(image->data, size, 1, file)) != 1) {
    printf("Error reading image data from %s.\n", filename);
    return 0;
  }
  for (i=0;i<size;i+=3) { 
    temp = image->data[i];
    image->data[i] = image->data[i+2];
    image->data[i+2] = temp;
  }
  return 1;
}


void LoadGLTextures() {	

  Image *image1;
  image1 = (Image *) malloc(sizeof(Image));
  if (image1 == NULL) {
    printf("Error allocating space for image");
    exit(0);
  }
  
  if (!ImageLoad("Arbre001.bmp", image1)) {
    exit(1);
  }        
  
  glGenTextures(1, (GLuint *)&texture[0]);
  glBindTexture(GL_TEXTURE_2D, texture[0]);

  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_LINEAR); 

  glTexImage2D(GL_TEXTURE_2D, 0, 3, image1->sizeX, image1->sizeY, 0, 
	       GL_RGB, GL_UNSIGNED_BYTE, image1->data);
}


void InitGL()
{
  LoadGLTextures();			
  glEnable(GL_TEXTURE_2D);		
  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  glClearDepth(1.0);				
  glDepthFunc(GL_LESS);			
  //  glEnable(GL_DEPTH_TEST);			
  glShadeModel(GL_SMOOTH);			 
  glEnable(GL_BLEND);	       
}


void ReSizeGLScene(int Width, int Height)
{
  if (Height==0)			
    Height=1;
  glViewport(0, 0, Width, Height);	
  
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  
  gluPerspective(45.0f,(GLfloat)Width/(GLfloat)Height,0.1f,100.0f);
  glMatrixMode(GL_MODELVIEW);
}

void DrawGLScene()
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);		
  glLoadIdentity();
  

  glTranslatef(0.0f,0.0f,z);
  glRotatef(yrot ,0.0f, 1.0f, 0.0f);


  glBindTexture(GL_TEXTURE_2D, texture[0]);   

  glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_COLOR);			


  glBegin(GL_QUADS);		               
  
  glNormal3f( 0.0f, 0.0f, 1.0f);                             
  glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f,  1.0f);	
  glTexCoord2f(1.0f, 0.0f); glVertex3f( 1.0f, -1.0f,  1.0f);	
  glTexCoord2f(1.0f, 1.0f); glVertex3f( 1.0f,  1.0f,  1.0f);	
  glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f,  1.0f,  1.0f);	
  
  
  glNormal3f(1.0f, 0.0f, 0.0f);
  glTexCoord2f(1.0f, 0.0f); glVertex3f(0.0f, -1.0f, 0.0f);
  glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f,  1.0f, 0.0f);
  glTexCoord2f(0.0f, 1.0f); glVertex3f(0.0f,  1.0f,  2.0f);	
  glTexCoord2f(0.0f, 0.0f); glVertex3f(0.0f, -1.0f,  2.0f);	
  

  
  glEnd(); 
  
  glutSwapBuffers();
}

void keyPressed(unsigned char key, int x, int y) 
{
  
  if (key == ESCAPE) 
    exit(0);                   
  if (key=='z') z--;
  if (key=='Z') z++;
  if (key=='r') yrot+=2;
  glutPostRedisplay();
}

int main(int argc, char **argv) 
{  
  
  glutInit(&argc, argv);  
  
  glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE  | GLUT_DEPTH | GLUT_ALPHA);  
  
  glutInitWindowSize(640, 480);  
  glutInitWindowPosition(0, 0);  
  glutCreateWindow("exemple37");  
  glutDisplayFunc(&DrawGLScene);  
  glutReshapeFunc(&ReSizeGLScene);
  glutKeyboardFunc(&keyPressed);
  InitGL();
  
  
  glutMainLoop();  
  
  return 1;
}

