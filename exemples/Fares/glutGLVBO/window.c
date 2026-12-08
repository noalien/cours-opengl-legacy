/* 
 * Exemple d'éclairage avec dessin de sphere.
 * Auteur : Fares BELHADJ (Lire COPYING)
 * Email  : amsi@ai.univ-paris8.fr
 * Date   : 22/10/2007
 *
 * Modified : 16/12/2009
 * Dominique Sobczyk
 * dom@ai.univ-paris8.Fr
 * changing old style glbegin/glend with new style array
 */

# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# if defined(__APPLE__) || defined(MACOSX)
# include <GLUT/glut.h> /* Ils auraient pu m'eviter ca ! */
# else
# define GL_GLEXT_PROTOTYPES 1
# include <GL/glut.h>
# endif

static        void myInitGL          (void);
static        void myReshape         (int l, int h);
static        void myDisplay         (void);
static        void myIdle            (void);
static        void mySpecialKeyboard (int k, int x, int y);
static        void myKeyboard        (unsigned char k, int x, int y);
static inline void myFPS             (void);
static        int  myInitSphere      (int slices, int stacks);
static        void myInitLighting    (void);
void DrawVector ( GLfloat x,  GLfloat y,  GLfloat z, 
		  GLfloat vx, GLfloat vy, GLfloat vz,
		  GLfloat R,  GLfloat G,  GLfloat B );

static int pause = 0, melon = 30, concombre = 20;
static float rayon = 0.6;

GLfloat       *sphere          = NULL;
GLuint        buffersid[1] = { 0 };

unsigned long  nbquads         = 0;
unsigned long  nbvertices      = 0;
GLdouble       fps             = 0;
GLint          normal          = 0;

# define SUCCESS        0x00
# define ERROR_NOMEMORY 0x01
# define FREE(a) if ((a)!=NULL) free((a)); (a) = NULL;

/* Parametres globaux pour le calcul de l'éclairage */
GLfloat lmodelamb[]  = { .4, .4, .4, 1.0 };     /* par défaut { 0.2, 0.2, 0.2, 1.0 } */
GLint   lmodellv     = 0;                       /* par défaut 0 ou GL_FALSE */
GLint   lmodelts     = GL_FALSE;                /* par défaut 0.0 ou GL_FALSE */
GLfloat lmodelcc     = GL_SINGLE_COLOR;         /* Si la couleur spéculaire est calculée séparément
						   de l'ambient et la diffuse */

/* Paramètre de la matière */
GLfloat matambient[]  = { 0.8, 0.1, 0.1, 1.0 }; /* par défaut ( 0.2, 0.2, 0.2, 1.0 ) */
GLfloat matdiffuse[]  = { 0.8, 0.1, 0.1, 1.0 }; /* par défaut ( 0.8, 0.8, 0.8, 1.0 ) */
GLfloat matambdiff[]  = { 0.8, 0.8, 0.8, 1.0 }; /* le défaut, c'est de prendre ambient et diffuse séparément */
GLfloat matspecular[] = { 0.8, 0.8, 0.8, 1.0 }; /* par défaut ( 0.0, 0.0, 0.0, 1.0 ) */
GLfloat matshininess  = 10.;                     /* par défaut 0. */
GLfloat matemission[] = { 0.1, 0.1, 0.1, 1.0 };  /* par défaut ( 0.0, 0.0, 0.0, 1.0 ) */
GLint   matcolind[]   = { 0, 1, 1 };            /* indice par défaut des composantes ambiante, diffuse et spéculaire */

/* Parametres pour l'eclairage de la lumière 0 */
GLfloat l0pos[]       = { 0.8, 0.8, 0.8, 1. }; /* par défaut { 0.0, 0.0, 1.0, 0.0 },
						   si w=0, lumière directionnelle, de position sinon */
GLfloat l0ambient[]   = { 0.5, 0.5, 0.5, 1.0 };  /* par défaut { 0.0, 0.0, 0.0, 1.0 } */
GLfloat l0diffuse[]   = { 0.7, 0.7, 0.7, 1.0 };  /* par défaut { 1.0, 1.0, 1.0, 1.0 } pour LIGHT0 
						 * { 0.0, 0.0, 0.0, 1.0 } pour les autres */
GLfloat l0specular[]  = { 0.8, 0.7, 0.7, 1.0 };  /* par défaut { 1.0, 1.0, 1.0, 1.0 } pour LIGHT0 
						  * { 0.0, 0.0, 0.0, 1.0 } pour les autres */
GLfloat l0spotdir[]   = { 1., -1., -1.0 };    /* par défaut { 0.0, 0.0, -1.0 } */

GLfloat l0spotcut     = 180.;                    /* par defaut 180. */
GLfloat l0spotexp     = 40.;                     /* par défaut 0.0 */
GLfloat l0constant    = 1.0;                     /* par défaut 1.0 */
GLfloat l0lineat      = 0.3;                     /* par défaut 0.0 */
GLfloat l0quadat      = 0.2;                     /* par défaut 0.0 */

/* un tout petit nain */
int main(int argc, char ** argv) {
  int w = 640, h = 480;

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowPosition(0, 0);
  glutInitWindowSize(w, h);
  glutCreateWindow("Hello le world !");

  myInitGL();

  glutDisplayFunc(myDisplay);
  glutIdleFunc(myIdle);
  glutReshapeFunc(myReshape);
  glutSpecialFunc(mySpecialKeyboard);
  glutKeyboardFunc(myKeyboard);
  glutMainLoop();

  return 0;
}

/* 
 * myInitGL : configurer les parametres GL.
 */
static void myInitGL(void) {

  glShadeModel(GL_SMOOTH);
  glDepthFunc(GL_LEQUAL);
  glFrontFace(GL_CCW);
  glCullFace(GL_BACK);
  glClearColor(0, 0, 0, 0);
  glClearDepth(1.0);
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
  glDisable(GL_CULL_FACE);
  glEnable(GL_DEPTH_TEST);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);

  if ( myInitSphere(concombre, melon) != SUCCESS ) {
    fprintf ( stdout, "Impossible d'allouer la mémoire pour initialiser la sphere!!!\n" );
    exit(0);
  }

  myInitLighting ( );

}

/* 
 * myReshape : modifier la matrice de projection selon le
 * redimensionnement de la fenetre glut.
 */
static void myReshape(int l, int h) {
  glViewport(0, 0, l, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(45.0, l / (float)h, 0.1, 100.0);
  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity( );
}

/*
 * myIdle : fonction appelee a chaque tour de boucle dans
 * glutLoop().
 */
static void myIdle(void) {

  myFPS();
  glutPostRedisplay();

}


static void mySpecialKeyboard(int k, int x, int y) {
  switch (k)
    {
    case GLUT_KEY_UP:
      concombre++;
      goto etiquette;
    case GLUT_KEY_DOWN:
      concombre--;
      goto etiquette;
    case GLUT_KEY_RIGHT:
      melon++;
      goto etiquette;
    case GLUT_KEY_LEFT:
      melon--;
    etiquette:
      myInitSphere(concombre, melon);
      break;
    }
}

static void myKeyboard(unsigned char k, int x, int y) {
  GLint v[2];

  switch(k) {
  case 'n':
    normal ^= 1;
    break;
  case ' ':
  case 'p':
    pause = !pause;
    break;
  case 'w':
    glGetIntegerv(GL_POLYGON_MODE, v);
    if(v[0] == GL_FILL)
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    break;
  case 'f':
    glGetIntegerv(GL_SHADE_MODEL, v);
    if(v[0] == GL_FLAT)
      glShadeModel(GL_SMOOTH);
    else
      glShadeModel(GL_FLAT);
    break;
  case 'l':
    if(glIsEnabled(GL_LIGHTING)) {
      glDisable(GL_LIGHTING);
      glDisable(GL_LIGHT0);
      glDisable(GL_LIGHT1);
      glDisable(GL_LIGHT2);
    } else {
      glEnable(GL_LIGHTING);
    }
    break;
  case '0':
    if(glIsEnabled(GL_LIGHT0)) 
      glDisable(GL_LIGHT0);
    else
      glEnable(GL_LIGHT0);
    break;
  case '1':
    if(glIsEnabled(GL_LIGHT1))
      glDisable(GL_LIGHT1);
    else
      glEnable(GL_LIGHT1);
    break;
  case '2':
    if(glIsEnabled(GL_LIGHT2))
      glDisable(GL_LIGHT2);
    else
      glEnable(GL_LIGHT2);
    break;

  case 'a':
    if ( lmodellv != 0 )
      lmodellv = 0;
    else 
      lmodellv = 1;
    break;
  case 'A':

    break;

  case 'z':
    if ( lmodelamb[0] <= 0.9
	 && lmodelamb[1] <= 0.9
	 && lmodelamb[2] <= 0.9 )
      {
	lmodelamb[0] += 0.1;
	lmodelamb[1] += 0.1;
	lmodelamb[2] += 0.1;
      }
    break;
  case 'Z':
    if ( lmodelamb[0] >= 0.1
	 && lmodelamb[1] >= 0.1
	 && lmodelamb[2] >= 0.1 )
      {
	lmodelamb[0] -= 0.1;
	lmodelamb[1] -= 0.1;
	lmodelamb[2] -= 0.1;
      }
    break;

  case 'e':
    if ( matambient[0] <= 0.9
	 && matambient[1] <= 0.9
	 && matambient[2] <= 0.9 )
      {
	matambient[0] += 0.1;
	matambient[1] += 0.1;
	matambient[2] += 0.1;
      }
    break;
  case 'E':
    if ( matambient[0] >= 0.1
	 && matambient[1] >= 0.1
	 && matambient[2] >= 0.1 )
      {
	matambient[0] -= 0.1;
	matambient[1] -= 0.1;
	matambient[2] -= 0.1;
      }
    break;

  case 'r':
    if ( matdiffuse[0] <= 0.9 
	 && matdiffuse[1] <= 0.9 
	 && matdiffuse[2] <= 0.9 )
      {
	matdiffuse[0] += 0.1;
	matdiffuse[1] += 0.1;
	matdiffuse[2] += 0.1;
      }
    break;
  case 'R':
    if ( matdiffuse[0] >= 0.1
	 && matdiffuse[1] >= 0.1
	 && matdiffuse[2] >= 0.1 )
      {
	matdiffuse[0] -= 0.1;
	matdiffuse[1] -= 0.1;
	matdiffuse[2] -= 0.1;
      }
    break;
  case 't':
    if ( matspecular[0] <= 0.9
	 && matspecular[1] <= 0.9
	 && matspecular[2] <= 0.9 )
      {
	matspecular[0] += 0.1;
	matspecular[1] += 0.1;
	matspecular[2] += 0.1;
      }
    break;
  case 'T':
    if ( matspecular[0] >= 0.1
	 && matspecular[1] >= 0.1
	 && matspecular[2] >= 0.1 )
      {
	matspecular[0] -= 0.1;
	matspecular[1] -= 0.1;
	matspecular[2] -= 0.1;
      }
    break;

  case 'y':
    if ( matshininess <= 123 )
      matshininess += 5;
    break;
  case 'Y':
    if ( matshininess >= 5 )
      matshininess -= 5;
    break;

  case 'u':
    if ( matemission[0] < 1
	 && matemission[1] < 1
	 && matemission[2] < 1 )
      {
	matemission[0] += 0.1;
	matemission[1] += 0.1;
	matemission[2] += 0.1;
      }
    break;
  case 'U':
    if ( matemission[0] > 0
	 && matemission[1] > 0
	 && matemission[2] > 0 )
      {
	matemission[0] -= 0.1;
	matemission[1] -= 0.1;
	matemission[2] -= 0.1;
      }
    break;

  case 'i':
    if ( l0spotexp <= 123 )
      l0spotexp += 5;
    break;
  case 'I':
    if ( l0spotexp >= 5 )
      l0spotexp -= 5;
    break;

  case 'o':
    if ( l0spotcut <= 175 )
      l0spotcut += 5;
    break;
  case 'O':
    if ( l0spotcut >= 5 )
      l0spotcut -= 5;
    break;

  case 'q':
    l0constant += 0.5;
    break;
  case 'Q':
    if ( l0constant >= 0.5 )
      l0constant -= 0.5;
    break;

  case 's':
    l0lineat += 0.5;
    break;
  case 'S':
    if ( l0lineat >= 0.5 )
      l0lineat -= 0.5;
    break;

  case 'd':
    l0quadat += 0.5;
    break;
  case 'D':
    if ( l0quadat >= 0.5 )
      l0quadat -= 0.5;
    break;

  case 27:
    exit(0);
  default:
    break;
  }
}

/*
 * myDisplay : calculer une rotation puis une translation dans le repere
 * MODELVIEW puis dessiner le triangle colore. incrementer l'angle de rotation.
 */
static void myDisplay(void) {
  static float a = 0.0;

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();
  glTranslatef(0.0f,0.0f,-3.5f);

  if( glIsEnabled(GL_LIGHTING)) {
    glDisable ( GL_LIGHTING );
    if ( l0pos[3] != 0 ) { /* source ponctuelle */
      /* On dessine une boule pour une lumiere positionnelle */
      glPushMatrix    ( );
      glTranslated    ( l0pos[0], l0pos[1], l0pos[2] );
      glColor3f       ( 1.0, 1.0, 1.0 );
      glutSolidSphere ( 0.05, 64, 64 );
      glPopMatrix     ( );
    } 
    else { /* source directionnelle */
      /* On dessine une droite pour la direction de la lumiere */
      glBegin ( GL_LINES );
      glColor3f  ( 1.0, 1.0, 1.0 );
      glVertex3f (  20*l0pos[0],  20*l0pos[1],  20*(l0pos[2]) );
      glVertex3f ( -20*l0pos[0], -20*l0pos[1], -20*(l0pos[2]) );
      glEnd ();
    }

    glLightfv ( GL_LIGHT0, GL_POSITION, l0pos );

    /* On definit les conditions d'eclairage */
    glLightfv ( GL_LIGHT0, GL_AMBIENT,  l0ambient );
    glLightfv ( GL_LIGHT0, GL_DIFFUSE,  l0diffuse );
    glLightfv ( GL_LIGHT0, GL_SPECULAR, l0specular );
    glLightfv ( GL_LIGHT0, GL_SPOT_DIRECTION,         l0spotdir );
    glLightf  ( GL_LIGHT0, GL_SPOT_EXPONENT,          l0spotexp );
    glLightf  ( GL_LIGHT0, GL_SPOT_CUTOFF,            l0spotcut );
    glLightf  ( GL_LIGHT0, GL_CONSTANT_ATTENUATION,   l0constant );
    glLightf  ( GL_LIGHT0, GL_LINEAR_ATTENUATION,     l0lineat );
    glLightf  ( GL_LIGHT0, GL_QUADRATIC_ATTENUATION,  l0quadat );

    /* On definit les caracteristiques de matière (ici global) 
       pour GL_FRONT_AND_BACK, GL_FRONT ou GL_BACK */
    glMaterialfv ( GL_FRONT, GL_AMBIENT,     matambient );
    glMaterialfv ( GL_FRONT, GL_DIFFUSE,     matdiffuse );
    glMaterialfv ( GL_FRONT, GL_SPECULAR,    matspecular );
    glMaterialfv ( GL_FRONT, GL_EMISSION,    matemission );
    glMaterialfv ( GL_FRONT, GL_SHININESS,   &matshininess );
    
    /* On définit le modèle de lumière utilisé */
    glLightModelfv ( GL_LIGHT_MODEL_AMBIENT,       lmodelamb );
    glLightModeli  ( GL_LIGHT_MODEL_LOCAL_VIEWER,  lmodellv );
    glLightModeli  ( GL_LIGHT_MODEL_TWO_SIDE,      lmodelts );
    glLightModelf  ( GL_LIGHT_MODEL_COLOR_CONTROL, lmodelcc ); /* autre mode possible GL_SEPARATE_SPECULAR_COLOR */

    glEnable ( GL_LIGHTING );
  }

  glRotatef(a, 0, 1, 0);

  // Utilisation des données des buffers
/*   glBindBuffer ( GL_ARRAY_BUFFER, buffersid[0] ); */
/*   glVertexPointer ( 3, GL_FLOAT, 6 * sizeof(GLfloat), ((float*)NULL + (3)) ); */
/*   glColorPointer  ( 3, GL_FLOAT, 6 * sizeof(GLfloat), 0 ); */
/*   /\* Affichage du vertex array definissant la sphere *\/ */
/*   glEnableClientState ( GL_VERTEX_ARRAY ); */
/*   glEnableClientState ( GL_COLOR_ARRAY ); */
/*   glEnableClientState ( GL_NORMAL_ARRAY ); */
/*   glColorPointer  ( 3, GL_FLOAT, 9*sizeof(GLfloat), ((GLfloat*)NULL+(6)) ); */
/*   glNormalPointer ( GL_FLOAT,    9*sizeof(GLfloat), ((GLfloat*)NULL) ); */
/*   glVertexPointer ( 3, GL_FLOAT, 9*sizeof(GLfloat), ((GLfloat*)NULL+(3)) ); */
/*   glDrawArrays ( GL_QUADS, 0, nbvertices ); */
/*   glDisableClientState ( GL_VERTEX_ARRAY ); */
/*   glDisableClientState ( GL_COLOR_ARRAY ); */
/*   glDisableClientState ( GL_NORMAL_ARRAY ); */

  glutSolidSphere ( 0.75f, 64, 32 );

  /* Affichage des normales en rouge */
/*   if ( normal == 1 ) { */
/*     unsigned long index = 0; */
/*     char light = 0; */
/*     if( glIsEnabled(GL_LIGHTING) ) { */
/*       light = 1; */
/*       glDisable ( GL_LIGHTING ); */
/*     } */
/*     for ( index=0 ; index<nbvertices ; index++ ) { */
/*       GLfloat x, y, z, vx, vy, vz; */
/*       x = sphere[index*9+3]; */
/*       y = sphere[index*9+4]; */
/*       z = sphere[index*9+5]; */      
/*       vx = sphere[index*9] / 5 ; */
/*       vy = sphere[index*9+1] / 5; */
/*       vz = sphere[index*9+2] / 5;  */
/*       DrawVector ( x, y, z, vx, vy, vz, 0, 0, 1 ); */
/*     } */
/*     if ( light == 1 ) */
/*       glEnable ( GL_LIGHTING ); */
/*   } */

  if ( !pause && fps>0 ) {
    a += 20 / fps;
  }
  else if ( !pause ) {
    a += 0.02;
  }

  if ( a >= 360 )
    a = 0;

  glutSwapBuffers();

}

int myInitSphere ( int slices, int stacks ) {

  int l_iErr = SUCCESS;

  /* Calcul de nombre de quads et de sommets */
  nbquads    = concombre * melon;
  nbvertices = nbquads * 4;

  /* Allocation de des sommets, couleurs et normales */
  if ( sphere == NULL ) {
    sphere = malloc ( 9 * nbvertices * sizeof *sphere );
  }

  if ( sphere == NULL ) {
    l_iErr = ERROR_NOMEMORY;
  }


  /* Remplissage de nos tableaux */
  if ( l_iErr == SUCCESS ) {
    int i,j;
    float theta, phi, r[2], x[2], y[2], z[2];
    unsigned long index = 0;

    for(i = 0; i < concombre; i++) {
      phi  = -M_PI_2 + i * M_PI / concombre;
      y[0] = sin(phi);
      y[1] = sin(phi + M_PI / concombre);
      r[0] = cos(phi);
      r[1] = cos(phi + M_PI / concombre);
      for(j = 0; j < melon; j++) {
	theta = j * 2.0 * M_PI / melon;
	x[0] = cos(theta);
	x[1] = cos(theta + 2.0 * M_PI / melon);
	z[0] = sin(theta);
	z[1] = sin(theta + 2.0 * M_PI / melon);

	/* les 4 sommets du quad :
	 *  M       M
	 *   +------+
	 *   |      |
	 *   |      |
	 *   |      |
	 *   +------+
	 *   M      M
	 */

	/* 1er sommet */
	/* Normale */
	sphere[index++] = r[0] * x[0];
	sphere[index++] = y[0];
	sphere[index++] = r[0] * z[0];

	/* Vertex */
	sphere[index++] = r[0] * x[0] * rayon;
	sphere[index++] = y[0] * rayon;
	sphere[index++] = r[0] * z[0] * rayon;

	/* Color */
	sphere[index++]  = 1; /* composante de couleur Rouge */
	sphere[index++]  = 0; /* composante de couleur Verte */
	sphere[index++]  = 0; /* composante de couleur Bleue */


	/* 2eme sommet */
	/* Normale */
	sphere[index++] = r[0] * x[1];
	sphere[index++] = y[0];
	sphere[index++] = r[0] * z[1];

	/* Vertex */
	sphere[index++] = r[0] * x[1] * rayon;
	sphere[index++] = y[0] * rayon;
	sphere[index++] = r[0] * z[1] * rayon;
	
	/* Color */
	sphere[index++]  = 1; /* composante de couleur Rouge */
	sphere[index++]  = 0; /* composante de couleur Verte */
	sphere[index++]  = 0; /* composante de couleur Bleue */
	

	/* 3eme sommet */
	/* Normale */
	sphere[index++] = r[1] * x[1];
	sphere[index++] = y[1];
	sphere[index++] = r[1] * z[1];

	/* Vertex */
	sphere[index++] = r[1] * x[1] * rayon;
	sphere[index++] = y[1] * rayon;
	sphere[index++] = r[1] * z[1] * rayon;

	/* Color */
	sphere[index++]  = 1; /* composante de couleur Rouge */
	sphere[index++]  = 0; /* composante de couleur Verte */
	sphere[index++]  = 0; /* composante de couleur Bleue */

	/* 4eme sommet */
	/* Normale */
	sphere[index++] = r[1] * x[0];
	sphere[index++] = y[1];
	sphere[index++] = r[1] * z[0];

	/* Vertex */
	sphere[index++] = r[1] * x[0] * rayon;
	sphere[index++] = y[1] * rayon;
	sphere[index++] = r[1] * z[0] * rayon;

	/* Color */
	sphere[index++]  = 1; /* composante de couleur Rouge */
	sphere[index++]  = 0; /* composante de couleur Verte */
	sphere[index++]  = 0; /* composante de couleur Bleue */
      }
    }


    /* Efface les buffers */
    glDeleteBuffers ( 1, buffersid );
    
    /* Génère un id de buffer stocké en buffersid[0] */
    glGenBuffers ( 1, buffersid );
    glBindBuffer ( GL_ARRAY_BUFFER, buffersid[0] );
    glBufferData ( GL_ARRAY_BUFFER, 9 * nbvertices * sizeof(GLfloat), sphere, GL_STATIC_DRAW );

    /* On pourrait effacer le tableau sphère car il a été copier par le driver opengl 
     * mais on l'utilise pour afficher les normales
     */
    /* FREE(sphere); */
  }

  return l_iErr;
}


/*
 * myFPS : compter le nombre de frames affiches. imprimer le
 * framerate toutes les 5 secondes.
 */
static inline void myFPS(void) {
  unsigned int t;
  static unsigned int t0 = 0, f = 0;

  f++;
  t = glutGet(GLUT_ELAPSED_TIME);
  if(t - t0 > 5000) {
    fps = (int)(1000.0 * f / (t - t0));
    fprintf ( stderr, "glutFPS:%f\n", fps );
    t0 = t;
    f  = 0;
  }

}

static void myInitLighting ( void )
{

  /* On definit les conditions d'eclairage */
  glLightfv ( GL_LIGHT0, GL_AMBIENT,  l0ambient );
  glLightfv ( GL_LIGHT0, GL_DIFFUSE,  l0diffuse );
  glLightfv ( GL_LIGHT0, GL_SPECULAR, l0specular );
  glLightfv ( GL_LIGHT0, GL_SPOT_DIRECTION,         l0spotdir );
  glLightf  ( GL_LIGHT0, GL_SPOT_EXPONENT,          l0spotexp );
  glLightf  ( GL_LIGHT0, GL_SPOT_CUTOFF,            l0spotcut );
  glLightf  ( GL_LIGHT0, GL_CONSTANT_ATTENUATION,   l0constant );
  glLightf  ( GL_LIGHT0, GL_LINEAR_ATTENUATION,     l0lineat );
  glLightf  ( GL_LIGHT0, GL_QUADRATIC_ATTENUATION,  l0quadat );
  
  /* On definit les caracteristiques de matière (ici global) 
     pour GL_FRONT_AND_BACK, GL_FRONT ou GL_BACK */
  glMaterialfv ( GL_FRONT, GL_AMBIENT,     matambient );
  glMaterialfv ( GL_FRONT, GL_DIFFUSE,     matdiffuse );
  glMaterialfv ( GL_FRONT, GL_SPECULAR,    matspecular );
  glMaterialfv ( GL_FRONT, GL_EMISSION,    matemission );
  glMaterialfv ( GL_FRONT, GL_SHININESS,   &matshininess );

  /* On définit le modèle de lumière utilisé */
  glLightModelfv ( GL_LIGHT_MODEL_AMBIENT,       lmodelamb );
  glLightModeli  ( GL_LIGHT_MODEL_LOCAL_VIEWER,  lmodellv );
  glLightModeli  ( GL_LIGHT_MODEL_TWO_SIDE,      lmodelts );
  glLightModelf  ( GL_LIGHT_MODEL_COLOR_CONTROL, lmodelcc ); /* autre mode possible GL_SEPARATE_SPECULAR_COLOR */

}

void DrawVector ( GLfloat x,  GLfloat y,  GLfloat z, 
		  GLfloat vx, GLfloat vy, GLfloat vz,
		  GLfloat R,  GLfloat G,  GLfloat B ) {

  glBegin ( GL_LINES );
  
  glColor3f  ( R, G, B );
  glVertex3f ( x, y, z );
  glVertex3f ( x+vx, y+vy, z+vz );

  glEnd ();

}
