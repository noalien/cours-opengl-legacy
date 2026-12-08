/* 
 * Exemple d'éclairage avec dessin de sphere.
 * Auteur : Fares BELHADJ (Lire COPYING)
 * Email  : amsi@ai.univ-paris8.fr
 * Date   : 22/10/2007
 *
 *
 * Modified : 16/12/2009
 * Dominique Sobczyk
 * dom@ai.univ-paris8.Fr
 * changing old style glbegin/glend with new style array
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#if defined(__APPLE__) || defined(MACOSX)
# include <GLUT/glut.h> /* Ils auraient pu m'eviter ca ! */
#else
# include <GL/glut.h>
#endif

static        void glutInitGL   (void);
static        void glutReshape  (int l, int h);
static        void glutDisplay  (void);
static        void glutIdle     (void);
static        void glutSpecialKeyboard(int k, int x, int y);
static        void glutKeyboard (unsigned char k, int x, int y);
static        void initSphere(int slices, int stacks);
static        void mySphere(int slices, int stacks);
static inline void glutFPS(void);


static int pause = 0, melon = 20, concombre = 10;
static GLuint sphereId = 0;

/* un tout petit nain */
int main(int argc, char ** argv) {
  int w = 640, h = 480;
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowPosition(0, 0);
  glutInitWindowSize(w, h);
  glutCreateWindow("Hello le world !");
  glutInitGL();
  glutDisplayFunc(glutDisplay);
  glutIdleFunc(glutIdle);
  glutReshapeFunc(glutReshape);
  glutSpecialFunc(glutSpecialKeyboard);
  glutKeyboardFunc(glutKeyboard);
  glutMainLoop();
  return 0;
}

/* 
 * glutInitGL : configurer les parametres GL.
 */
static void glutInitGL(void) {
  glShadeModel(GL_SMOOTH);
  glDepthFunc(GL_LEQUAL);
  glFrontFace(GL_CCW);
  glCullFace(GL_BACK);
  glClearColor(0, 0, 0, 0);
  glClearDepth(1.0);
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
  glDisable(GL_CULL_FACE);
  glEnable(GL_DEPTH_TEST);

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  glDisable(GL_LIGHTING);
  glDisable(GL_LIGHT0);
  
  initSphere(concombre, melon);
}

/* 
 * glutReshape : modifier la matrice de projection selon le
 * redimensionnement de la fenetre glut.
 */
static void glutReshape(int l, int h) {
  glViewport(0, 0, l, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(45.0, l / (float)h, 0.1, 100.0);
  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity( );
}

/*
 * glutIdle : fonction appelee a chaque tour de boucle dans
 * glutLoop().
 */
static void glutIdle(void) {
  glutFPS();
  glutPostRedisplay();
}


static void glutSpecialKeyboard(int k, int x, int y) {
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
      initSphere(concombre, melon);
      break;
    }
}

static void glutKeyboard(unsigned char k, int x, int y) {
  GLint v[2];
  switch(k) {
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
    } else {
      glEnable(GL_LIGHTING);
      glEnable(GL_LIGHT0);
    }
    break;
  case 27:
  case 'q':
    exit(0);
  default:
    break;
  }
}

/*
 * glutDisplay : calculer une rotation puis une translation dans le repere
 * MODELVIEW puis dessiner le triangle colore. incrementer l'angle de rotation.
 */
static void glutDisplay(void) {
  static float a = 0.0;
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();
  glTranslatef(0.0f,0.0f,-3.5f);
  glRotatef(a, 0, 1, 0);
  glCallList(sphereId);
  if(!pause)
    a += 0.2;
  glutSwapBuffers();
}

static void initSphere(int slices, int stacks) {
  if(sphereId) {
    glDeleteLists(sphereId, 1);
  }
  sphereId = glGenLists(1);
  glNewList( sphereId, GL_COMPILE );
  glColor3f ( 0.0, 0.0, 1.0 );
  mySphere(slices, stacks);
  glEndList();
}

/*
 * mySphere : dessine une sphere unitaire de slices coupes verticales
 * et stacks tranches horizontales ; cette fonction utilise des QUADS.
 */
static void mySphere(int slices, int stacks) {
  int i,j;
  float theta, phi, r[2], x[2], y[2], z[2];
  glBegin(GL_QUADS);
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
      glNormal3f(r[0] * x[0], y[0], r[0] * z[0]);
      glVertex3f(r[0] * x[0], y[0], r[0] * z[0]);
      glNormal3f(r[0] * x[1], y[0], r[0] * z[1]);
      glVertex3f(r[0] * x[1], y[0], r[0] * z[1]);
      glNormal3f(r[1] * x[1], y[1], r[1] * z[1]);
      glVertex3f(r[1] * x[1], y[1], r[1] * z[1]);
      glNormal3f(r[1] * x[0], y[1], r[1] * z[0]);
      glVertex3f(r[1] * x[0], y[1], r[1] * z[0]);
    }
  }
  glEnd();
}

/*
 * glutFPS : compter le nombre de frames affiches. imprimer le
 * framerate toutes les 5 secondes.
 */
static inline void glutFPS(void) {
  unsigned int t;
  static unsigned int t0 = 0, f = 0;
  f++;
  t = glutGet(GLUT_ELAPSED_TIME);
  if(t - t0 > 5000) {
    fprintf(stderr, "glutFPS:%6d\n",
            (int)(1000.0 * f / (t - t0)));
    t0 = t;
    f  = 0;
  }
}

