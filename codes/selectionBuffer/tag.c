int i;
glPushMatrix(); 
glInitNames();
glPushName(0);
glLoadIdentity();
glTranslatef(0.0f,0.0f,-3.5f);
for(i = 0; i < n_objets; i++) {
  glPushMatrix();
  glLoadName(objets[i].id);
  glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, objets[i].color);
  glRotatef(objets[i].a, 0, 1, 0);
  glTranslatef(objets[i].p[0], objets[i].p[1], objets[i].p[2]);
  glScalef(objets[i].r, objets[i].r, objets[i].r);
  glCallList(sphereId);
  glPopMatrix();
 }
glPopName();
glPopMatrix();   

