/*
  Blending 2D

  Gestion de la transparence entre deux triangles. 
  L'etat blending doit etre active et les parametres
  de la fonction de blending entre la source et la destination
  sont fournis.

  Pour plus de commentaires, se referer aux exemples precedents
*/



#include <GL/glut.h> 
#include <stdlib.h> 
#include <stdio.h>

static int leftFirst = GL_TRUE; 

/* Initialize alpha blending function. */ 
static void init(void) { 
  glEnable (GL_BLEND); 


/* La source c'est tout ce qui rentre, la destination c'est tout ce
   qui est déjà dessiné. Donc dans le cas du second triangle, le
   premier est deja dessiné et sera recouvert par le second */
  //glBlendFunc (GL_ONE, GL_ZERO);
  

  /*Dans ce second cas, les valeurs de ce qui est source sont celle
    spécifié par la couleur de l'objet, et celle de la destination
    sont 1-celle existante.*/
  glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 

  glShadeModel (GL_FLAT); 
  glClearColor (0.0, 0.0, 0.0, 0.0); 
}

static void drawLeftTriangle(void) { 
  /* draw yellow triangle on LHS of screen */ 
  glBegin (GL_TRIANGLES); 
  glColor4f(1.0, 1.0, 0.0, 0.5); 
  glVertex3f(0.1, 0.9, 0.0); 
  glVertex3f(0.1, 0.1, 0.0); 
  glVertex3f(0.7, 0.5, 0.0); 
  glEnd(); 
} 

static void drawRightTriangle(void) { 
  /* draw cyan triangle on RHS of screen */ 
  glBegin (GL_TRIANGLES); 
  glColor4f(0.0, 1.0, 1.0, 0.5); 
  glVertex3f(0.9, 0.9, 0.0); 
  glVertex3f(0.3, 0.5, 0.0);
  glVertex3f(0.9, 0.1, 0.0); 
  glEnd(); 
} 

void display(void) { 
  glClear(GL_COLOR_BUFFER_BIT); 

  glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
  //  glBlendFunc (GL_ONE, GL_ZERO);
  if (leftFirst) { 
    printf("LeftFirst\n");
	drawLeftTriangle(); 
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
	drawRightTriangle(); 
  } 
  else { 
    printf("right first\n");
	drawRightTriangle(); 
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
	drawLeftTriangle(); 
  } 
  glFlush(); 
} 

void reshape(int w, int h) { 
  glViewport(0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode(GL_PROJECTION); 
  glLoadIdentity(); 
  if (w <= h) 
	gluOrtho2D (0.0, 1.0, 0.0, 1.0*(GLfloat)h/(GLfloat)w); 
  else 
	gluOrtho2D (0.0, 1.0*(GLfloat)w/(GLfloat)h, 0.0, 1.0); 
} 

void keyboard(unsigned char key, int x, int y) { 
  switch (key) { 
  case 't': 
	leftFirst = !leftFirst; 
	glutPostRedisplay(); 
	break; 
  case 'q': /* Escape key */ 
	exit(0); 
	break; 
  default: 
	break; 
  } 
}

int main(int argc, char** argv) { 
  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGBA); 
  glutInitWindowSize (200, 200); 
  glutCreateWindow (argv[0]); 
  init(); 
  glutReshapeFunc (reshape); 
  glutKeyboardFunc (keyboard); 
  glutDisplayFunc (display); 
  glutMainLoop(); 
  return 0; 
}
