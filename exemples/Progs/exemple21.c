/*
  Eclairage du systeme planaitaire, modification lumiere postionnelle

  Des evenements clavier modifient les proprietes de la lumiere positionnelle
  Le cutoff et la direction sont modifies.

  Pour plus de commentaires, se referer aux exemples precedents
*/

#include <GL/glut.h> 

static int year = 0, day = 0, month = 0; 

/* booleen pour la direction de la lumiere */
static int direction = 0;

/* angle pour le cutoff */
static int angle=45;

void 
init(void) { 

  glClearColor (0.0, 0.0, 0.0, 0.0); 
  glShadeModel (GL_SMOOTH); 

  glEnable(GL_DEPTH_TEST);

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);

} 

void 
display(void) { 
  /*La lumière*/
  GLfloat light_position[] = { 1.5, 0.0, 0.0, 1.0 };
  GLfloat light_ambient[] = { 0.0, 0.0, 0.0, 1.0 }; 
  GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 1.0 }; 
  GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 }; 
  GLfloat spot_direction1[] = { 3.0, 0.0, 0.0 }; 
  GLfloat spot_direction2[] = { -1.0, 0.0, 0.0 }; 

  /*De l'or*/
  GLfloat mat_ambiant[]={0.24725, 0.1995, 0.0745};
  GLfloat mat_diffuse[]={0.75164, 0.60648, 0.22648};
  GLfloat mat_specular[]={0.628281, 0.555802, 0.366065};
  GLfloat mat_shininess[]={0.4};

  /*De l'argent*/
  GLfloat mat1_ambiant[]={0.19225, 0.19225, 0.19225};
  GLfloat mat1_diffuse[]={ 0.50754, 0.50754, 0.50754};
  GLfloat mat1_specular[]={0.508273, 0.508273, 0.508273};
  GLfloat mat1_shininess[]={0.4};

  /*Du chrome*/
  GLfloat mat2_ambiant[]={0.25, 0,25, 0,25};
  GLfloat mat2_diffuse[]={0.4, 0.4, 0.4};
  GLfloat mat2_specular[]={ 0.774597, 0.774597, 0.774597};
  GLfloat mat2_shininess[]={0.6};

  /*De la jade*/
  GLfloat mat3_ambiant[]={0.135, 0.2225, 0.1575};
  GLfloat mat3_diffuse[]={0.54, 0.89, 0.63};
  GLfloat mat3_specular[]={0.316228, 0.316228, 0.316228};
  GLfloat mat3_shininess[]={0.1};

  /*Positionne la lumière*/
  glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.5);
  glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.5); 
  glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.8);
  glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient); 
  glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse); 
  glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular); 
  glLightfv(GL_LIGHT0, GL_POSITION, light_position);
  glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, angle);
  if (direction){
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spot_direction1);
  }
  else{ 
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spot_direction2);
  }

  glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
  glColor3f (1.0, 1.0, 1.0); 
  glPushMatrix(); 

  glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambiant);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
  glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
  glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
  glutSolidSphere(1.0, 40, 40); 
  /* draw sun */ 
  glRotatef ((GLfloat) year, 0.0, 1.0, 0.0); 
  glTranslatef (2.0, 0.0, 0.0); 
  glPushMatrix();
  glRotatef ((GLfloat) day, 0.0, 1.0, 0.0); 

  glMaterialfv(GL_FRONT, GL_AMBIENT, mat1_ambiant);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, mat1_diffuse);
  glMaterialfv(GL_FRONT, GL_SPECULAR, mat1_specular);
  glMaterialfv(GL_FRONT, GL_SHININESS, mat1_shininess);
  
  glutSolidSphere(0.2, 40, 40); 

  /* draw smaller planet */ 
  glPopMatrix();
  glPushMatrix();

  glRotatef ((GLfloat) month, 0.0, 1.0, 0.0); 
  glTranslatef (0.5, 0.0, 0.0); 
  glMaterialfv(GL_FRONT, GL_AMBIENT, mat2_ambiant);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, mat2_diffuse);
  glMaterialfv(GL_FRONT, GL_SPECULAR, mat2_specular);
  glMaterialfv(GL_FRONT, GL_SHININESS, mat2_shininess);

  glutSolidSphere(0.1, 40, 40); 

  glPopMatrix();
  glRotatef ((GLfloat) month, 1.0, 0.0, 0.0); 
  glTranslatef (0.0, 0.5, 0.0); 


  glMaterialfv(GL_FRONT, GL_AMBIENT, mat3_ambiant);
  glMaterialfv(GL_FRONT, GL_DIFFUSE, mat3_diffuse);
  glMaterialfv(GL_FRONT, GL_SPECULAR, mat3_specular);
  glMaterialfv(GL_FRONT, GL_SHININESS, mat3_shininess);

  glutSolidSphere(0.1, 40, 40); 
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
	  angle = (angle + 10) % 90;
	  break; 
    case 'i': 
	  direction = (direction+1) % 2;
	  break; 
	default: 
	  break; 
  } 
  glutPostRedisplay(); 
	  
} 

int 
main(int argc, char** argv) { 
  
  glutInit(&argc, argv); 
  glutInitDisplayMode (GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB); 
  glutInitWindowSize (500, 500); 
  glutInitWindowPosition (100, 100); 
  glutCreateWindow (argv[0]); 
  init (); 
  glutDisplayFunc(display);
  glutReshapeFunc(reshape); 
  glutKeyboardFunc(keyboard); 
  glutMainLoop(); 
  return 0; 
}
