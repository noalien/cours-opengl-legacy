/*
  L'interet du double buffer pour l'animation
  
  Dans le main commenter un des deux glutInitDisplayMode

  Pour plus de commentaires, se referer a l exemple 1
*/

#include <GL/gl.h> 
#include <GL/glu.h> 
#include <GL/glut.h> 
#include <stdlib.h> 

static GLfloat spin = 0.0;

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0);
  glShadeModel (GL_FLAT);
  glColor3f(247.0/255.0, 111.0/255.0, 220.0/255.0);

} 

void 
display(void) { 

  glClear(GL_COLOR_BUFFER_BIT);
  glPushMatrix();
  glRotatef(spin, 0.0, 0.0, 1.0);
  glRectf(-25.0, -25.0, 25.0, 25.0);
  glPopMatrix();
  glutSwapBuffers();
} 

void 
spinDisplay(void) { 
  spin = spin + 4.0;
  glColor3f(1.0, 0.0, 0.0);
  glutPostRedisplay();
} 

void 
spinDisplayInv(void) { 
  spin = spin - 2.0;
  glColor3f(0.0, 0.0, 1.0);
  glutPostRedisplay();
} 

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
      glutIdleFunc(spinDisplay);
    break;
  case GLUT_MIDDLE_BUTTON: 
    if (state == GLUT_DOWN) 
      glutIdleFunc(NULL);
    break;
  case GLUT_RIGHT_BUTTON: 
    if (state == GLUT_DOWN) 
      glutIdleFunc(spinDisplayInv);
    break;
  default: 
    break;
  } 
} 

int 
main(int argc, char** argv) {
  glutInit(&argc, argv);

//  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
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
