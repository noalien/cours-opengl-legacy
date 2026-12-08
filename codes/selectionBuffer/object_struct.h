/*
 * Infos sur les spheres ...
 */
typedef struct objet_t objet_t;

struct objet_t {
  GLuint id; /* identifiant (nom) utilise dans le mode selection */
  GLfloat p[3], r, a, da; /* position, rayon, angle et variatioon d'angle */
  GLfloat color[4]; /* material */
};


