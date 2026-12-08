/*
  Combinaison de transformation III(Soleil, Terre, Lune)+ FPS

  Ajout du calcul de nombre de Frames par seconde
  On appelle constamment display avec idleFunc pour calculer le FPS
  Pour plus de commentaires, se referer aux exemples precedents

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 
#include <stdio.h>

static GLfloat year = 0, day = 0, month = 0; 
static int t1 = 0, t2 = 0, fps = 0;

float x=0.0;
float y=0.0;
float z=5.0;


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
} 

void 
display(void) { 
  glLoadIdentity(); 

  gluLookAt (x, y, z, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0); 
  glClear (GL_COLOR_BUFFER_BIT); 
  glPushMatrix(); 
  glColor3f (1.0, 1.0, 0.0); 
  glutSolidSphere(1.0, 20, 16); 
  /* draw sun */ 
  glRotatef (year, 0.0, 1.0, 0.0); 
  glTranslatef (2.0, 0.0, 0.0); 

  glPushMatrix();
  glRotatef (day, 0.0, 1.0, 0.0); 
  glColor3f (0.0, 0.0, 1.0); 
  glutSolidSphere(0.2, 10, 8); 
  glPopMatrix();

  glPushMatrix();
  glRotatef (month, 0.0, 1.0, 0.0); 
  glTranslatef (0.5, 0.0, 0.0); 
  glColor3f (0.5, 0.5, 0.5); 
  glutSolidSphere(0.1, 10, 8); 
  glPopMatrix();

  glRotatef (month, 1.0, 0.0, 0.0); 
  glTranslatef (0.0, 0.5, 0.0); 
  glColor3f (0.5, 0.5, 0.5); 
  glutSolidSphere(0.1, 10, 8); 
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
} 

void 
keyboard (unsigned char key, int t1, int t2) { 
  
  switch (key)	{ 
	case 'd': 
	  day +=  10; 
      break; 
    case 'D': 
	  day -= 10; 
	  break; 
	case 'a': 
      year += 5; 
      break; 
    case 'A': 
	  year -= 5; 
	  break; 
	case 'm': 
	  month += 10; 
      break; 
    case 'M': 
	  month -= 10; 
	  break; 
    case 't': 
	  day+=20; month+=5; year+=1;
	  break; 
    case 'x': 
      x+=0.2;
      break; 
    case 'y': 
      y+=0.2;
      break; 
    case 'z':
      z+=0.2; 
      break; 
    case 'X': 
      x-=0.2;
      break; 
    case 'Y': 
      y-=0.2;
      break; 
    case 'Z':
      z-=0.2; 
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
