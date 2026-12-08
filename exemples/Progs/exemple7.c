/*
  Utilisation d'un tableau d'indice pour referencer les points

  Un tableau de point et un tableau d'indice sont crees. 
  Chaque triplet du tableau d'indice materialise le numero
  du point dans le tableau de point.

  Pour plus de commentaires, se referer aux exemples precedents
*/

/*
  Comment calculer les normales aux sommets

  Pour trois points d'un triangle ABC, on calcule le produit vectoriel
  entre les vecteurs AB et AC. On normalise le vecteur obtenu et 
  on obtient la normale normalisee au point A.

  Il est important que les normales soient normalisees 
  (influence sur le calcul d'eclairage)

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define X .525731112119133606 
#define Z .850650808352039932 

static GLfloat vdata[12][3] = { {-X, 0.0, Z}, {X, 0.0, Z}, {-X, 0.0, -Z}, 
								{X, 0.0, -Z}, {0.0, Z, X}, {0.0, Z, -X}, 
								{0.0, -Z, X}, {0.0, -Z, -X}, {Z, X, 0.0}, 
								{-Z, X, 0.0}, {Z, -X, 0.0}, {-Z, -X, 0.0} }; 

static GLuint tindices[20][3] = { {0,4,1}, {0,9,4}, {9,5,4}, {4,5,8}, 
								  {4,8,1}, {8,10,1}, {8,3,10}, {5,3,8}, 
								  {5,2,3}, {2,7,3}, {7,10,3}, {7,6,10}, 
								  {7,11,6}, {11,0,6}, {0,1,6}, {6,1,10}, 
								  {9,0,11}, {9,11,2}, {9,2,5}, {7,2,11} }; 



/* Fonction permettant de normaliser un vecteur de trois float */
void 
normalize(float v[3]) { 
  GLfloat d;
  d = sqrt(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]); 
  if (d == 0.0) { 
	printf("zero length vector\n"); 
	return; 
  } 
  v[0] /= d; 
  v[1] /= d; 
  v[2] /= d; 
} 

/* Fonction calculant le produit vectoriel de deux vecteurs */
void 
normcrossprod(float v1[3], float v2[3], float out[3]) { 

  out[0] = v1[1]*v2[2] - v1[2]*v2[1]; 
  out[1] = v1[2]*v2[0] - v1[0]*v2[2]; 
  out[2] = v1[0]*v2[1] - v1[1]*v2[0]; 
  normalize(out); 
}


void 
init(void){

  /* couleur d'arriere plan */
  glClearColor(0.0, 0.0, 0.0, 0.0);

  /* initialisation du repere */
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}


void
display(void){
  int i; 

  /* vide les buffers */
  glClear (GL_COLOR_BUFFER_BIT);

  /* specifie une couleur de dessin */
  glColor3f(1.0, 1.0, 1.0);

  /* Changement du mode de dessin du polygone */
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); 
  glBegin(GL_TRIANGLES); 
  for (i = 0; i < 20; i++) { 
	glVertex3fv(&vdata[tindices[i][0]][0]);
	glVertex3fv(&vdata[tindices[i][1]][0]);
	glVertex3fv(&vdata[tindices[i][2]][0]);
  } 
  glEnd();

  glFlush();
}

int
main(int argc, char **argv){
  
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(250, 250);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Bonjour");
  init();
  glutDisplayFunc(display);
  glutMainLoop();
  return 0;
}
