/*
  Dessine un carre blanc sur fond noir
  Fait tourner le carre autour  de l'axe Z
*/

#include <GL/glut.h>
#include <stdlib.h>

/* angle de rotation */
GLfloat spin=0.0;


/* Fonction display appelee a chaque evenement display */
void
display(void){
  
  /* vide le buffer */
  glClear(GL_COLOR_BUFFER_BIT);
  
  /* specifie une couleur de dessin */
  glColor3f(1.0, 1.0, 1.0);
  glRotatef(spin, 0.0,0.0, 1.0);
 
  /* dessine un carre dans la couleur precedemment specifiee */
  glBegin(GL_POLYGON);
  glVertex2f(-10, -10);
  glVertex2f(-10, 10);
  glVertex2f(10, 10);
  glVertex2f(10, -10);

  glEnd();

  /* Force l'affichage et echange les buffers */
  glutSwapBuffers();
}

void spinD(){
  spin+=2.0;
  /* Generation d'un evenement display */
  glutPostRedisplay();
}

void 
init(void){

  /* couleur d'arriere plan */
  glClearColor(0.0, 0.0, 0.0, 0.0);

  /* initialisation du repere et de la perspective cavaliere*/
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-20.0, 20.0, -20.0, 20.0, -1.0, 1.0);
}


int
main(int argc, char **argv){
  /* Initialise glut */
  glutInit(&argc, argv);
  /* Couleur en rgb et double buffer pour animation */
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  /* taille de la fenetre */
  glutInitWindowSize(250, 250);
  /* position coin haut/gauche de la fenetre */
  glutInitWindowPosition(100, 100);
  /* Creation de la fenetre et titre */
  glutCreateWindow("Bonjour");

  /* les invariants de la partie OpenGL*/
  init();

  /* Les fonctions a appeler en fonction d evenements */
  /* pas d evenement */
  glutIdleFunc(spinD);
  /* evenement display */
  glutDisplayFunc(display);

  /* boucle d'attente d evenements */
  glutMainLoop();
  return 0;
}


