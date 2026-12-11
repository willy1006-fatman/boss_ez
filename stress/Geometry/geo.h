// Geometry prelude: the full Basic.cpp. #define GEO_DOUBLE before including for Pt = P<double>
// (Basic.cpp spells the coordinate type "ll" only in Pt and abs2).
#include "../common.h"
#ifdef GEO_DOUBLE
#define ll double
#endif
#define Cir Cir_basic // Sort.cpp's Arc needs Cir::id; use the same layout plus id
#include "../../codebook/Geometry/Basic.cpp"
#undef Cir
#undef ll
struct Cir { Pt o; double r; int id = 0; };
static_assert(sizeof(Cir_basic) > 0);
