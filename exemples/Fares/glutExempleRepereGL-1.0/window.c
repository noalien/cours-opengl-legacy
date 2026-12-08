/* 
 * glutGLexemple01 : utilisation d'OpenGL avec la glut ; exemple
 * minimaliste.
 *
 * Auteur : Fares BELHADJ (Lire COPYING) 
 *
 * Email : amsi@ai.univ-paris8.fr 
 *
 * Date : 10/10/2007
 */

#if defined(__APPLE__) || defined(MACOSX)
# include <GLUT/glut.h> /* Ils auraient pu m'eviter ca ! */
#else
# include <GL/glut.h>
#endif

static void glutInitGL  (int w, int h);
static void glutDisplay (void);
static void glutIdle    (void);

/* un tout petit nain */
int main(int argc, char ** argv) {
  int w = 320, h = 240;
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
  glutInitWindowPosition(0, 0);
  glutInitWindowSize(w, h);
  glutCreateWindow("Repère GL");
  glutInitGL(w, h);
  glutDisplayFunc(glutDisplay);
  glutIdleFunc(glutIdle);
  glutMainLoop();
  return 0;
}

/* 
 * glutInitGL : configurer les options GL avec matrice de projection
 * reglee sur ortho.
 */
static void glutInitGL(int w, int h) {
  glClearColor(1, 1, 1, 1);
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity( );
  glFrustum(-1.0, 1.0, -1.0, 1.0, 4.0, 10.0);
  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity( );
  glTranslatef(0, 0, -5);
  glRotatef( 30, 1, 0, 0);
  glRotatef(-30, 0, 1, 0);
}

/*
 * glutDisplay : calculer une rotation dans le repère MODELVIEW puis
 * dessiner le carre blanc.
 */
static void glutDisplay(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  glLineWidth(4.0);
  glBegin(GL_LINE);

  glColor3f(.5, 0, 0);
  glVertex3f(0, 0, 0);
  glVertex3f(1, 0, 0);

  glColor3f(0, .5, 0);
  glVertex3f(0, 0, 0);
  glVertex3f(0, 1, 0);

  glColor3f(0, 0, .5);
  glVertex3f(0, 0, 0);
  glVertex3f(0, 0, 1);

  glEnd();
  glutSwapBuffers();
}

/*
 * glutIdle : fonction appelee a chaque tour de boucle dans
 * glutLoop().
 */
static void glutIdle(void) {
  glutPostRedisplay();
}
