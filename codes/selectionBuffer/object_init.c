#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

/* Calcule un nombre pseudo-aleatoire dans l'intervalle [0, 1[. Ici la
 * distribution est uniforme.
 */
#define u_rand() (rand() / (RAND_MAX + 1.0))
/* Calcule un nombre pseudo-aleatoire dans l'intervalle [-1, 1[. Ici
 * la distribution est uniforme.
 */
#define su_rand() (2.0 * (rand() / (RAND_MAX + 1.0)) - 1.0)

static objet_t * objets = NULL;
static GLuint n_objets = 0, sphereId = 0;

static void initObjets(int n) {
  float s;
  int i, j;
  if(objets) {
    free(objets); objets = NULL;
  }
  objets = malloc((n_objets = n) * sizeof * objets);
  assert(objets);
  for(i = 0; i < n_objets; i++) {
    objets[i].id = i + 1;
    objets[i].r  = 0.05 + 0.1 * u_rand();
    objets[i].a  = 0.0;
    objets[i].da = 45.0 + 90.0 * u_rand();
    for(j = 0; j < 3; j++)
      objets[i].p[j] = su_rand();
    do {
      for(j = 0, s = 0.0; j < 3; j++)
        s += (objets[i].color[j] = MAX(0, su_rand()));
    } while(s < 0.4);
    objets[i].color[4] = 1.0;
  }
}
