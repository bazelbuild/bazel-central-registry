#include <ode/ode.h>

static void nearCallback(void *data, dGeomID o1, dGeomID o2) {
  (void)o1;
  (void)o2;
  (*static_cast<int *>(data))++;
}

int main() {
  dInitODE();
  dSpaceID space = dHashSpaceCreate(0);
  dGeomID g1 = dCreateSphere(space, 1.0);
  dGeomID g2 = dCreateSphere(space, 1.0);
  dGeomSetPosition(g1, 0.0, 0.0, 0.0);
  dGeomSetPosition(g2, 0.5, 0.0, 0.0);
  int pairs = 0;
  dSpaceCollide(space, &pairs, &nearCallback);
  dSpaceDestroy(space);
  dCloseODE();
  return pairs == 1 ? 0 : 1;
}
