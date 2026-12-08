/*
  Illustration de combinaison de transformations
  
  Dans la fonction display, on peut soit faire :
  - une rotation suivie d'une translation
  - une translation suivie d'une rotation

  Pour plus de commentaires, se referer aux exemples precedents
*/


#include <GL/gl.h> 
#include <GL/glu.h> 
#include <GL/glut.h> 
#include <stdlib.h> 

static GLint spin = 0;

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0);
  glShadeModel (GL_FLAT);
} 

void 
display(void) { 

  glClear(GL_COLOR_BUFFER_BIT);
  glPushMatrix();
  if (spin==0){
    glRotatef(45.0, 0.0, 0.0, 1.0);
    glTranslatef(50.0, 0.0, 0.0);
    glColor3f(1.0, 0.0, 1.0);
  }
  else {
    glTranslatef(50.0, 0.0, 0.0);
    glRotatef(45.0, 0.0, 0.0, 1.0);
    glColor3f(1.0, 1.0, 1.0);
  }
  glRectf(-25.0, -25.0, 25.0, 25.0);
  glPopMatrix();
  glFlush();
} 

void 
spinDisplay(void) { 
  if (spin==1) spin=0;
  else  spin = 1;
  glutPostRedisplay();
} 

void 
reshape(int w, int h) { 

  glViewport (0, 0, (GLsizei) w, (GLsizei) h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(-100.0, 100.0, -100.0, 100.0, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
} 

void
mouse(int button, int state, int x, int y) { 
  switch (button) { 
  case GLUT_LEFT_BUTTON: 
    if (state == GLUT_DOWN) 
      spinDisplay();
    break;
  default: 
    break;
  } 
} 

int 
main(int argc, char** argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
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
