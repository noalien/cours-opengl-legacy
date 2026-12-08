/*
  Plaquage de textures sur un plan et une sphere

  Un loader est necessaire (bmp).
  Un quadric est utilise pour plaquer la texture sur une sphere
  
  Il faut activer les textures

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 
#include <GL/glu.h> 
#include <unistd.h>
#include <stdio.h> 
#include <stdlib.h>
#include <math.h>  

/* Le textures sont identifiees par des id stockes dans des GLuint */
GLuint texture2;
GLuint texture1;
/* Declaration du quadric */
GLUquadricObj *quadAtmosphere;

/* La structure pour stocker l'image lue */
typedef struct {
    unsigned long sizeX;
    unsigned long sizeY;
    char *data;
} Image;

/* fonctions utilisees par le loader */
static 
unsigned int getint(FILE *fp) {
  int c, c1, c2, c3;
  c = getc(fp);  
  c1 = getc(fp);  
  c2 = getc(fp);  
  c3 = getc(fp);
  
  return ((unsigned int) c) +   
    (((unsigned int) c1) << 8) + 
    (((unsigned int) c2) << 16) +
    (((unsigned int) c3) << 24);
}

static 
unsigned int getshort(FILE *fp) {
  int c, c1;
  
  c = getc(fp);  
  c1 = getc(fp);

  return ((unsigned int) c) + (((unsigned int) c1) << 8);
}

/* Le loader de bmp */
int 
ImageLoad(char *filename, Image *image) 
{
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

    image->sizeX = getint (file);
    
    image->sizeY = getint (file);
    size = image->sizeX * image->sizeY * 3;

    planes = getshort(file);
    if (planes != 1) {
	printf("Planes from %s is not 1: %u\n", filename, planes);
	return 0;
    }

    bpp = getshort(file);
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

/* fonction utilisee pour charger les textures */
void 
Init2(){

  Image *image1;
  
  image1 = (Image *) malloc(sizeof(Image));
  if (image1 == NULL) {
    printf("Probleme d'allocation d'espace memoire\n");
  }
  
  /* Chargement de l'image dans la structure Image */
  if (!ImageLoad("ciel.bmp", image1)) {
    printf("Impossible d'ouvrir ce fichier\n");
  }        
  
  /* Reservation d'un id de texture */
  glGenTextures(1, &texture2);
  
  /* Les operations suivantes de texture s'appliqueront a l'id binde */
  glBindTexture(GL_TEXTURE_2D, texture2); 
  /* Parametres de la texture : repetition sur les axes
	 et interpolation lineaire lors d'agrandissement ou reduction */
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  /* Chargement de la texture */
  glTexImage2D(GL_TEXTURE_2D, 0, 3, image1->sizeX, image1->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, image1->data);
  
  /* On pourrait faire du mipmapping */
  //gluBuild2DMipmaps(GL_TEXTURE_2D, 3, image1->sizeX, image1->sizeY, GL_RGB, GL_UNSIGNED_BYTE, image1->data);

  /* Declaration du quadric */
  quadAtmosphere=gluNewQuadric();
  gluQuadricNormals(quadAtmosphere, GLU_SMOOTH);
  gluQuadricTexture(quadAtmosphere, GL_TRUE);

  /* Chargement de l'image */
  if (!ImageLoad("ciel.bmp", image1)) {
    printf("Impossible d'ouvrir ce fichier\n");
  }        
  
  glGenTextures(1, &texture1);
  
  glBindTexture(GL_TEXTURE_2D, texture1); 
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D, 0, 3, image1->sizeX, image1->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, image1->data);
  
  /* On pourrait ici aussi faire du mipmapping */
  //gluBuild2DMipmaps(GL_TEXTURE_2D, 3, image1->sizeX, image1->sizeY, GL_RGB, GL_UNSIGNED_BYTE, image1->data);
  
  free(image1->data);
  free(image1);

  /*Les textures ont ete chargees sur la carte 
	et il est inutile de conserver les images en ram */

}

void 
init(void) { 

  /* Activation des textures 2D */
  glEnable(GL_TEXTURE_2D);            
  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_FLAT); 
  glEnable(GL_DEPTH_TEST);
} 

void 
display(void) { 

  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
  glColor3f (1.0, 1.0, 1.0); 

  /* Pour plaquer une texture sur un objet, il suffit de binder son id */
  glBindTexture(GL_TEXTURE_2D, texture2);    
  glPushMatrix();
  glRotatef(90,1, 0, 0);
  gluSphere(quadAtmosphere,10,10,10);
  glPopMatrix();

  
  glBindTexture(GL_TEXTURE_2D, texture1);    

  glBegin(GL_TRIANGLES);
  glTexCoord2f(0, 0);
  glVertex3f(10,0,10);
  glTexCoord2f(0, 20);
  glVertex3f(10,0,-10);
  glTexCoord2f(20, 20);
  glVertex3f(-10,0,-10);
    
  glEnd();

  glFlush();
} 

void 
reshape (int w, int h) { 
  
  glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode (GL_PROJECTION); 
  glLoadIdentity (); 
  gluPerspective(60.0, (GLfloat) w/(GLfloat) h, 1.0, 20.0); 
  glMatrixMode(GL_MODELVIEW); 
  glLoadIdentity(); 
  gluLookAt (0.0, 5.0, 5.0, 0.0, 0.0, -50.0, 0.0, 1.0, 0.0); 
} 

int
main(int argc, char** argv) { 
  
  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_DEPTH | GLUT_SINGLE | GLUT_RGB); 
  glutInitWindowSize (500, 500); 
  glutInitWindowPosition (100, 100); 
  glutCreateWindow (argv[0]); 
  init (); 
  Init2();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape); 
  glutMainLoop(); 
  return 0; 
}
