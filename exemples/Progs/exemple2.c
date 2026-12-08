/*
  Illustration des methodes de remplissage
  FLAT et SMOOTH

  OpenGL est une machine a etat et la fonction
  glShadeModel permet de changer l'etat definissant le mode de remplissage
  Dans cet exemple l'etat est modifie par des evenements souris

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/gl.h> 
#include <GL/glu.h> 
#include <GL/glut.h> 
#include <stdlib.h> 

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_SMOOTH);
} 

void 
display(void) { 

  glClear(GL_COLOR_BUFFER_BIT);
  glPushMatrix();

  glBegin(GL_TRIANGLES);
  glColor3f(1.0, .0, .0);
  glVertex2f(0.0, 25);
  glColor3f(.0, 1.0, .0);
  glVertex2f(-25, 0.0);
  glColor3f(.0, .0, 1.0);
  glVertex2f(25, 0);
  glEnd();
  glPopMatrix();
  glutSwapBuffers();
} 

/* 
   Fonction appelee a chaque redimentionnement de fenetre
   w, h correspondent a la largeur et hauteur de la nouvelle fenetre
   Apres execution, un evenement display est genere
*/
void 
reshape(int w, int h) { 

  glViewport (0, 0, (GLsizei) w, (GLsizei) h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-50.0, 50.0, -50.0, 50.0, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
} 

void 
mouse(int button, int state, int x, int y) { 
  switch (button) { 
  case GLUT_LEFT_BUTTON: 
    if (state == GLUT_DOWN) 
      glShadeModel(GL_SMOOTH);
    break;
  case GLUT_RIGHT_BUTTON: 
    if (state == GLUT_DOWN) 
      glShadeModel(GL_FLAT);
    break;
  default: 
    break;
  } 
  glutPostRedisplay();
} 

int 
main(int argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowSize (250, 250);
  glutInitWindowPosition (100, 100);
  glutCreateWindow (argv[0]);
  init ();
  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMainLoop();
  return 0;
}
