/*
  Application de transformations sur l'objet lumiere III

  Dans cet exemple la lumière bouge avec la camera

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 

static int spin = 0; 
static int ex=0, ey=0, ez = 10;
static int upx=0, upy=1, upz=0;

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_SMOOTH); 
  glEnable(GL_LIGHTING); 
  glEnable(GL_LIGHT0); 
  glEnable(GL_DEPTH_TEST); 
}


void 
display(void) { 
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
  glPushMatrix(); 
  gluLookAt (ex+spin, ey+spin, ez, 0.0, 0.0, 0.0, upx, upy, upz); 
  glutSolidTorus (0.275, 0.85, 8, 15); 
  glPopMatrix(); 
  glutSwapBuffers(); 
}

void 
reshape (int w, int h) {
  GLfloat light_position[] = { 0.0, 0.0, 0.0, 1.0 };
 
  glViewport(0, 0, (GLint) w, (GLint) h); 
  glMatrixMode(GL_PROJECTION); 
  glLoadIdentity(); 
  gluPerspective(40.0, (GLfloat) w/(GLfloat) h, 1.0, 100.0); 
  glMatrixMode(GL_MODELVIEW); 
  glLoadIdentity(); 
  glLightfv(GL_LIGHT0, GL_POSITION, light_position);
} 

void 
mouse(int button, int state, int x, int y) { 
  switch (button) { 
  case GLUT_LEFT_BUTTON: 
	if (state == GLUT_DOWN) { 
	  spin = (spin + 1) % 20; 
	  glutPostRedisplay(); } 
	break; 
  default: 
	break; 
  } 
} 

int 
main(int argc, char** argv) { 

  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH); 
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
