/*
  Combinaison de transformation I (Soleil, Terre, Lune)

  Utilisation des evenements clavier
  Lorsqu'un objet est derriere un autre on le voit
  Utilisation de la pile de matrice

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 

/* variables globales pour memoriser les angles */
static GLfloat year = 0, day = 0, month = 0; 

void 
init(void) { 
  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_FLAT); 
} 

void 
display(void) { 

  glClear (GL_COLOR_BUFFER_BIT); 
  glColor3f (1.0, 1.0, 1.0); 
  /* sauvegarde matrice */
  glPushMatrix(); 
  glutWireSphere(1.0, 16, 16); 
  /* draw sun */ 
  glRotatef (year, 0.0, 1.0, 0.0); 
  glTranslatef (2.0, 0.0, 0.0); 
  /* sauvegarde matrice */
  glPushMatrix();
  glRotatef (day, 0.0, 1.0, 0.0); 
  glutWireSphere(0.2, 10, 8); 
  /* draw earth */ 
  /* restaure la matrice */
  glPopMatrix();
  glRotatef (month, 0.0, 1.0, 0.0); 
  glTranslatef (0.5, 0.0, 0.0); 
  /* dessine la lune */
  glutWireSphere(0.1, 10, 8); 
  /* restaure la matrice */
  glPopMatrix();
  glutSwapBuffers();
} 

void 
reshape (int w, int h) { 
  
  glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
  glMatrixMode (GL_PROJECTION); 
  glLoadIdentity (); 
  gluPerspective(60.0, (GLfloat) w/(GLfloat) h, 1.0, 20.0); 
  glMatrixMode(GL_MODELVIEW); 
  glLoadIdentity(); 
  gluLookAt (0.0, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0); 
} 

void 
keyboard (unsigned char key, int x, int y) { 
  
  switch (key)	{ 
	case 'd': 
	  day +=  10; 
      break; 
    case 'D': 
	  day -= 10; 
	  break; 
	case 'y': 
      year += 5; 
      break; 
    case 'Y': 
	  year -= 5; 
	  break; 
	case 'm': 
	  month += 10; 
      break; 
    case 'M': 
	  month -= 10; 
	  break; 
    case 'a': 
	  day+=20; month+=5; year+=1;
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
  /* Fonction appelee lors d'un evenement clavier */
  glutKeyboardFunc(keyboard); 
  glutMainLoop(); 
  return 0; 
}
