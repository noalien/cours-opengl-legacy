/*
  Combinaison de transformation IV(Soleil, Terre, Lune)+ FPS

  Transformation un peu plus complexes !

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 
#include <stdio.h>

static int year = 0, day = 0, month = 0; 
static int t1 = 0, t2 = 0, fps = 0;

void
FPS(void){

  t1 = glutGet(GLUT_ELAPSED_TIME);
  if(t1 - t2 > 1000) {
	printf("%g\n", (1000.0 * fps)/(t1-t2));
	t2 = t1;
	fps = 0;
  }
  fps++;
}

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_FLAT); 
  glEnable(GL_DEPTH_TEST);
} 

void 
display(void) { 
  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
  glPushMatrix();

  glColor3f (1.0, 1.0, 0.0); 
  glutSolidSphere(1.0, 20, 16); 
  /* draw sun */

  /*draw earth*/
  glColor3f (0.0, 0.0, 1.0); 
  glRotatef(year, 0.0, 1.0, 0.0);
  glTranslatef(2.0, 0.0, 0.0);
  glPushMatrix();
  glRotatef(day, 0.0, 1.0, 0.0);
  glutSolidSphere(0.5, 20, 16); 

  glPopMatrix();

  glColor3f (0.5, 0.5, 0.5); 
  glRotatef(60, 0.0, 0.0, 1.0);
  glRotatef(month, 0.0, 1.0, 0.0);
  glTranslatef(1.0, 0.0, 0.0);
  glutSolidSphere(0.1, 20, 16); 


  glPopMatrix();
  glPushMatrix();  

  /*draw mars*/
  glColor3f (1.0, 0.0, 0.0); 
  glRotatef(45.0, 0.0, 0.0, 1.0);  
  glRotatef(year/2.0, 0.0, 1.0, 0.0);  
  glTranslatef(-4.0, 0.0, 0.0);
  glutSolidSphere(0.6, 20, 16); 
  
  
  glPopMatrix();
  glutSwapBuffers();
  FPS();
} 

void 
reshape (int w, int h) { 
  
  glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode (GL_PROJECTION); 
  glLoadIdentity (); 
  gluPerspective(60.0, (GLfloat) w/(GLfloat) h, 1.0, 20.0); 
  glMatrixMode(GL_MODELVIEW); 
  glLoadIdentity(); 
  gluLookAt (0.0, 0.0, 10.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0); 
} 

void 
keyboard (unsigned char key, int x, int y) { 
  
  switch (key)
	{ 
	case 'a':
	  day = day + 10; 
	  year = year + 1; 
	  month = month+10;
	  break;
	case 'd': 
	  day = day + 10; 
      break; 
    case 'D': 
	  day = day - 10; 
	  break; 
	case 'y': 
      year = year + 5; 
      break; 
    case 'Y': 
	  year = year - 5; 
	  break; 
	case 'm': 
	  month = month + 10; 
      break; 
    case 'M': 
	  month = month - 10; 
	  break; 
	default: 
	  break; 
	} 
  glutPostRedisplay(); 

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
  glutKeyboardFunc(keyboard); 
  glutIdleFunc(display); 
  glutMainLoop(); 
  return 0; 
}
