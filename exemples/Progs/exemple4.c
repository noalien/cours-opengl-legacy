/*
  Changer l'epaisseur et les motifs utilises pour tracer des lignes

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/gl.h> 
#include <GL/glut.h> 

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_FLAT); 
} 

void 
display(void) {
  int i; 

  glClear (GL_COLOR_BUFFER_BIT); 
  /* select white for all lines */ 
  glColor3f (1.0, 1.0, 1.0);

  /* Activaion de la gestion des motifs */
  glEnable (GL_LINE_STIPPLE); 
  /* Forme du motif */
  glLineStipple (1, 0x0101); 

  glBegin(GL_LINES); 
  glVertex2f(50.0, 125.0);
  glVertex2f(150.0, 125.0); 
  glEnd(); 

  /* Changement de motif ...*/
  glLineStipple (1, 0x00FF); 
  glBegin(GL_LINES); 
  glVertex2f(150.0, 125.0);
  glVertex2f(250.0, 125.0); 
  glEnd(); 

  glLineStipple (1, 0x1C47); 
  glBegin(GL_LINES); 
  glVertex2f(250.0, 125.0);
  glVertex2f(350.0, 125.0); 
  glEnd(); 

  /* Changement d'epaisseur */
  glLineWidth (5.0); 
  glLineStipple (1, 0x0101); 
  glBegin(GL_LINES); 
  glVertex2f(50.0, 100.0);
  glVertex2f(150.0, 100.0); 
  glEnd(); 

  glLineStipple (1, 0x00FF); 
  glBegin(GL_LINES); 
  glVertex2f(150.0, 100.0);
  glVertex2f(250.0, 100.0); 
  glEnd(); 

  glLineStipple (1, 0x1C47); 
  glBegin(GL_LINES); 
  glVertex2f(250.0, 100.0);
  glVertex2f(350.0, 100.0); 
  glEnd(); 

  glLineWidth (1.0); 
  glLineStipple (1, 0x1C47); 
  glBegin (GL_LINE_STRIP); 
  for (i = 0; i < 7; i++) {
	glVertex2f (50.0 + ((GLfloat) i * 50.0), 75.0); 
  }
  glEnd (); 
  

  for (i = 0; i < 6; i++) { 
	glBegin(GL_LINES); 
	glVertex2f(50.0+(GLfloat)i*50.0, 50.0);
	glVertex2f(50.0+(GLfloat)(i+1)*50.0, 50.0); 
	glEnd(); 
  } 
  
  glLineStipple (5, 0x1C47); 
  glBegin(GL_LINES); 
  glVertex2f(50.0, 25.0);
  glVertex2f(350.0, 25.0); 
  glEnd(); 
  
  glDisable (GL_LINE_STIPPLE); 
  glFlush (); 
} 

void 
reshape (int w, int h) { 
  glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode (GL_PROJECTION); 
  glLoadIdentity (); 
  gluOrtho2D (0.0, (GLdouble) w, 0.0, (GLdouble) h); 
} 

int 
main(int argc, char** argv) { 
  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB); 
  glutInitWindowSize (400, 150); 
  glutInitWindowPosition (100, 100); 
  glutCreateWindow (argv[0]); 
  init (); 
  glutDisplayFunc(display);
  glutReshapeFunc(reshape); 
  glutMainLoop(); 
  return 0; 
}
