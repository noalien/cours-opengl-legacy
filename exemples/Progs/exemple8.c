/*
  Recuperer les valeurs d'une matrice et changer la position de la camera
  
  Dans la fonction reshape on recupere les valeurs de la matrice de projection
  Lors d'un evenement souris, la fonction idle est changee.
  Cette nouvelle fonction modifie la position de la camera

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/gl.h> 
#include <GL/glu.h> 
#include <GL/glut.h> 
#include <stdlib.h> 
#include <stdio.h>

static GLfloat spin = 0.0;

void 
init(void) { 

  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_FLAT); 
} 

void 
display(void) { 
  glClear (GL_COLOR_BUFFER_BIT); 
  glColor3f (1.0, 1.0, 1.0); 
  glLoadIdentity (); 
  /* Position et orientation de la camera */
  gluLookAt (0.0, spin, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0); 
  /* redimensionne */
  glScalef (1.0, 2.0, 1.0); 
  glutWireCube (1.0); 
  glutSwapBuffers();
} 

void 
reshape (int w, int h) { 
  GLfloat v[16];
  int i;

  glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode (GL_PROJECTION); 
  glLoadIdentity (); 
  glFrustum (-1.0, 1.0, -1.0, 1.0, 1.5, 20.0); 
  /* recupere la matrice de projection */
  glGetFloatv(GL_PROJECTION_MATRIX, v);
  for (i=0; i<16; i++){
    printf("%f\n", v[i]);
  }

  glMatrixMode (GL_MODELVIEW); 
} 

void 
spinDisplay(void) {   
  spin = spin + .01;
  glutPostRedisplay();
} 

void 
mouse(int button, int state, int x, int y) { 
  switch (button) { 
  case GLUT_LEFT_BUTTON: 
    if (state == GLUT_DOWN) 
      glutIdleFunc(spinDisplay);
    break;
  case GLUT_RIGHT_BUTTON: 
    if (state == GLUT_DOWN) 
	  exit(0);
    break;
  default: 
    break;
  } 
} 

int 
main(int argc, char** argv) { 
  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB); 
  glutInitWindowSize (500, 500); 
  glutInitWindowPosition (100, 100); 
  glutCreateWindow (argv[0]); 
  init (); 
  glutDisplayFunc(display); 
  glutReshapeFunc(reshape); 
  glutMouseFunc(mouse);
  glutMainLoop(); 
  return 0; 
}
