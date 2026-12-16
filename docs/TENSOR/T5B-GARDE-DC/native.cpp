// A. Le seul composant du produit inclus ici est le fichier figé.
#include "dsp/Envelope.h"
extern "C" void native_setup(sbd::DcGuard* dc, int hz) { dc->setup(hz, 5.); }
extern "C" double native_process(sbd::DcGuard* dc, double x) { return dc->process(x); }
